#include <SmartCube.h>
#include <string.h>

namespace CubeMenu
{

static const char *const BooleanChoices[] = {"Off", "On"};

static const char *const ExtraInfo[] = {"Pre: 1.0", "Curr: 2.0"};

static const char *const MultipleChoices[] = {"10%", "20%", "30%", "40%", "50%", "60%", "70%", "80%", "90%", "100%"};

static SmartCube::MenuItem InfoItems[] = {
    {"Firmware", "2.0", SmartCube::MenuItemKind::Display, ExtraInfo, SIZEOF(ExtraInfo), 0, nullptr,
     SmartCube::PersistentFieldId::None},
    {"Battery", "4.12 V", SmartCube::MenuItemKind::Choice, MultipleChoices, SIZEOF(MultipleChoices), 0, nullptr,
     SmartCube::PersistentFieldId::None},
    {"Charge", "100%", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
    {"Display", "128 x 64", SmartCube::MenuItemKind::Display, ExtraInfo, SIZEOF(ExtraInfo), 0, nullptr,
     SmartCube::PersistentFieldId::Brightness},
    {"I2C", "400 kHz", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
    {"Frmwrk", "Arduino", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
    {"Platf", "ESP8266", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
    {"Build", "Demo", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
};

static SmartCube::MenuItem ContactItems[] = {
    {"Proj", "SmartCube", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
    {"Author", "Krakycro", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr,
     SmartCube::PersistentFieldId::None},
    {"Version", "2.0", SmartCube::MenuItemKind::Display, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
};

static SmartCube::MenuItem SettingsItems[] = {
    {"Beep Mut", nullptr, SmartCube::MenuItemKind::Choice, BooleanChoices, SIZEOF(BooleanChoices), 0, nullptr,
     SmartCube::PersistentFieldId::BeepMuted},
    {"Brightness", nullptr, SmartCube::MenuItemKind::Choice, MultipleChoices, SIZEOF(MultipleChoices), 0, nullptr,
     SmartCube::PersistentFieldId::Brightness},
    {"Reset", nullptr, SmartCube::MenuItemKind::Confirm, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None,
     SmartCube::MenuItemAction::Reset},
    {"Save", nullptr, SmartCube::MenuItemKind::Confirm, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None,
     SmartCube::MenuItemAction::Save},
    {"Back", nullptr, SmartCube::MenuItemKind::Back, nullptr, 0, 0, nullptr, SmartCube::PersistentFieldId::None},
};

static const SmartCube::MenuTab Tabs[] = {
    {"Info", InfoItems, sizeof(InfoItems) / sizeof(InfoItems[0]), false, false},
    {"Settings", SettingsItems, sizeof(SettingsItems) / sizeof(SettingsItems[0]), false, false},
    {"Contact", ContactItems, sizeof(ContactItems) / sizeof(ContactItems[0]), false, true},
};

} // namespace CubeMenu

struct CubeMenuState
{
    SmartCube::Controller *controller = nullptr;
    SmartCube::Menu menu;
    SmartCube::PersistentData persistentData;
};

inline void handleMenuChange(const SmartCube::MenuItem &item, void *context)
{
    CubeMenuState &state = *static_cast<CubeMenuState *>(context);
    SmartCube::PersistentDataStore store;

    switch (item.persistentField)
    {
    case SmartCube::PersistentFieldId::BeepMuted:
        state.persistentData.beepMuted = item.choiceIndex != 0;
        state.controller->buzzer().setMuted(state.persistentData.beepMuted);
        break;
    case SmartCube::PersistentFieldId::Brightness:
        state.persistentData.brightness                 = (item.choiceIndex + 1) * 25;
        state.controller->settings().perDisplayContrast = state.persistentData.brightness;
        break;
    case SmartCube::PersistentFieldId::None:
        break;
    }

    switch (item.action)
    {
    case SmartCube::MenuItemAction::Reset:
        state.persistentData.beepMuted         = SmartCubeConfig::Buzzer::BeepMuted;
        state.persistentData.brightness        = SmartCubeConfig::OledContrast;
        CubeMenu::SettingsItems[0].choiceIndex = 0;
        CubeMenu::SettingsItems[1].choiceIndex = 2;
        break;
    case SmartCube::MenuItemAction::Save:
        state.persistentData.beepMuted  = CubeMenu::SettingsItems[0].choiceIndex != 0;
        state.persistentData.brightness = (CubeMenu::SettingsItems[1].choiceIndex + 1) * 25;
        state.controller->buzzer().setMuted(state.persistentData.beepMuted);
        break;
    case SmartCube::MenuItemAction::None:
        break;
    }
    store.save(state.persistentData);
}

inline void handleCubeMenuClick(SmartCube::ButtonId button, void *context)
{
    CubeMenuState &state = *static_cast<CubeMenuState *>(context);

    if (button == SmartCube::ButtonId::Left)
    {
        if (state.menu.isSubmenuOpen())
        {
            state.menu.previousSubmenuItem();
        }
        else if (state.menu.isShowingItems())
        {
            state.menu.previousItem();
        }
        else
        {
            state.menu.previousTab();
        }
    }
    else if (button == SmartCube::ButtonId::Right)
    {
        if (state.menu.isSubmenuOpen())
        {
            state.menu.nextSubmenuItem();
        }
        else if (state.menu.isShowingItems())
        {
            state.menu.nextItem();
        }
        else
        {
            state.menu.nextTab();
        }
    }
    else
    {
        state.menu.activate();
    }

    state.controller->beep();
}

inline void handleCubeMenuLongClick(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        static_cast<CubeMenuState *>(context)->menu.back(false);
    }
}

void *configCubeMenu(SmartCube::Controller &controller)
{
    static CubeMenuState state;
    state = CubeMenuState();
    controller.registerChannel(SmartCube::ControlCHannels::CH_MENU, 1u);
    return &state;
}

inline bool initCubeMenu(SmartCube::Controller &controller, void *context)
{
    if (context == nullptr)
    {
        return false;
    }

    CubeMenuState &state = *static_cast<CubeMenuState *>(context);
    state.controller     = &controller;
    SmartCube::PersistentDataStore store;
    store.load(state.persistentData);
    state.menu.setTabs(CubeMenu::Tabs, sizeof(CubeMenu::Tabs) / sizeof(CubeMenu::Tabs[0]));
    CubeMenu::SettingsItems[0].choiceIndex = state.persistentData.beepMuted ? 1 : 0;
    CubeMenu::SettingsItems[1].choiceIndex = state.persistentData.brightness / 25 - 1;
    state.menu.setChangeHandler(handleMenuChange, &state);

    SmartCube::ButtonController &buttons = controller.buttons();
    buttons.setClickHandler(SmartCube::ButtonId::Left, handleCubeMenuClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Middle, handleCubeMenuClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Right, handleCubeMenuClick, &state);
    buttons.setLongClickHandler(SmartCube::ButtonId::Middle, handleCubeMenuLongClick, &state);
    return true;
}

inline SmartCube::ControlCHannels interactiveCubeMenu(SmartCube::Controller &controller, void *context)
{
    if (context == nullptr)
    {
        return SmartCube::ControlCHannels::CH_INIT;
    }

    CubeMenuState &state = *static_cast<CubeMenuState *>(context);
    state.menu.render(controller.display());
    return state.menu.isExitRequested() ? SmartCube::ControlCHannels::CH_INIT : SmartCube::ControlCHannels::CH_MENU;
}
