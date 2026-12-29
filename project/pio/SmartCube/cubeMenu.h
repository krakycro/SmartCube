#include <SmartCube.h>

namespace CubeMenu
{

static const char *const RefreshChoices[]   = {"20", "30", "60"};
static const char *const ContrastChoices[]  = {"32", "64", "128", "255"};
static const char *const BooleanChoices[]   = {"Off", "On"};
static const char *const FrequencyChoices[] = {"500", "1000", "2000"};
static const char *const DurationChoices[]  = {"50", "100", "250"};
static const char *const TestChoices[]      = {"10", "20", "50"};

static SmartCube::MenuItem InfoItems[] = {
    {"Firmware", "2.0", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Battery", "4.12 V", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Charge", "100%", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Display", "128 x 64", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"I2C", "400 kHz", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Frmwrk", "Arduino", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Platf", "ESP8266", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Build", "Demo", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
};

static SmartCube::MenuItem ContactItems[] = {
    {"Proj", "SmartCube", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Repo", "GitHub", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Author", "Krakycro", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Doc", "README", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"License", "Open", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
    {"Version", "2.0", SmartCube::MenuItemKind::Display, nullptr, 0, 0},
};

static SmartCube::MenuItem SettingsItems[] = {
    {"Refr Hz", nullptr, SmartCube::MenuItemKind::Choice, RefreshChoices, 3, 2},
    {"Contrast", nullptr, SmartCube::MenuItemKind::Choice, ContrastChoices, 4, 0},
    {"Toast Inv", nullptr, SmartCube::MenuItemKind::Choice, BooleanChoices, 2, 0},
    {"Beep Freq", nullptr, SmartCube::MenuItemKind::Choice, FrequencyChoices, 3, 1},
    {"Beep Dur", nullptr, SmartCube::MenuItemKind::Choice, DurationChoices, 3, 1},
    {"Beep Mut", nullptr, SmartCube::MenuItemKind::Choice, BooleanChoices, 2, 0},
    {"Test Var", nullptr, SmartCube::MenuItemKind::Choice, TestChoices, 3, 0},
    {"Reset", nullptr, SmartCube::MenuItemKind::Submenu, nullptr, 0, 0},
    {"Save", nullptr, SmartCube::MenuItemKind::Submenu, nullptr, 0, 0},
    {"Back", nullptr, SmartCube::MenuItemKind::Submenu, nullptr, 0, 0},
};

static const SmartCube::MenuTab Tabs[] = {
    {"Info", InfoItems, sizeof(InfoItems) / sizeof(InfoItems[0]), false},
    {"Settings", SettingsItems, sizeof(SettingsItems) / sizeof(SettingsItems[0]), true},
    {"Contact", ContactItems, sizeof(ContactItems) / sizeof(ContactItems[0]), false},
};

} // namespace CubeMenu

struct CubeMenuState
{
    SmartCube::Controller *controller = nullptr;
    SmartCube::Menu menu;
};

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

    state.controller->buzzer().beep();
}

inline void handleCubeMenuLongClick(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        static_cast<CubeMenuState *>(context)->menu.back();
    }
}

void *configCubeMenu(SmartCube::Controller &controller)
{
    static CubeMenuState state;
    state = CubeMenuState();
    state.menu.setTabs(CubeMenu::Tabs, sizeof(CubeMenu::Tabs) / sizeof(CubeMenu::Tabs[0]));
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
    return state.menu.isExitRequested() ? SmartCube::ControlCHannels::CH_MAIN : SmartCube::ControlCHannels::CH_MENU;
}
