#include <SmartCube.h>
#include <string.h>

namespace CubeTerminal
{

static const bool IconHome[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth] = {
    {false, false, false, false, false, false, false, false, false, false, false, false},
    {false, false, false, false, true, true, true, true, false, false, false, false},
    {false, false, false, true, true, true, true, true, true, false, false, false},
    {false, true, true, true, false, false, false, false, true, true, false, false},
    {false, true, true, false, false, false, false, false, false, true, true, false},
    {false, true, true, false, true, true, true, true, false, true, true, false},
    {false, true, true, false, true, false, false, true, false, true, true, false},
    {false, true, true, false, true, false, false, true, false, true, true, false},
    {false, true, true, false, true, true, true, true, false, true, true, false},
    {false, false, false, false, false, false, false, false, false, false, false, false},
};

static const bool IconGear[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth] = {
    {false, false, false, false, true, true, true, true, false, false, false, false},
    {false, false, false, true, false, false, false, false, true, false, false, false},
    {false, false, true, false, false, true, true, false, false, true, false, false},
    {false, true, false, false, true, false, false, true, false, false, true, false},
    {false, true, false, true, false, false, false, false, true, false, true, false},
    {false, true, false, true, false, false, false, false, true, false, true, false},
    {false, true, false, false, true, false, false, true, false, false, true, false},
    {false, false, true, false, false, true, true, false, false, true, false, false},
    {false, false, false, true, false, false, false, false, true, false, false, false},
    {false, false, false, false, true, true, true, true, false, false, false, false},
};

static const bool IconTerminal[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth] = {
    {false, false, false, false, false, false, false, false, false, false, false, false},
    {false, false, true, true, false, false, false, false, false, false, false, false},
    {false, false, false, true, true, false, false, false, false, false, false, false},
    {false, false, false, false, true, true, false, false, false, false, false, false},
    {false, false, false, false, false, true, true, false, false, false, false, false},
    {false, false, false, false, false, true, true, false, false, false, false, false},
    {false, false, false, false, true, true, false, false, false, false, false, false},
    {false, false, false, true, true, false, false, false, false, false, false, false},
    {false, false, true, true, false, false, false, false, false, false, false, false},
    {false, false, false, false, false, false, false, false, false, false, false, false},
};

static SmartCube::MenuItem Items[] = {
    {"Home", nullptr, SmartCube::MenuItemKind::Display, nullptr, 0, 0, &IconHome},
    {"Cube", nullptr, SmartCube::MenuItemKind::Display, nullptr, 0, 0, &IconGear},
    {"Menu", nullptr, SmartCube::MenuItemKind::Display, nullptr, 0, 0, &IconTerminal},
};

static const SmartCube::MenuTab Tabs[] = {
    {nullptr, Items, sizeof(Items) / sizeof(Items[0]), true, false},
};

} // namespace CubeTerminal

struct CubeTerminalState
{
    SmartCube::Controller *controller = nullptr;
    SmartCube::Menu menu;
    SmartCube::ControlCHannels targetChannel = SmartCube::ControlCHannels::CH_EDIT;
};

inline void handleCubeTerminalClick(SmartCube::ButtonId button, void *context)
{
    CubeTerminalState &state = *static_cast<CubeTerminalState *>(context);
    if (button == SmartCube::ButtonId::Left)
    {
        state.menu.previousItem();
    }
    else if (button == SmartCube::ButtonId::Right)
    {
        state.menu.nextItem();
    }
    else
    {
        state.menu.activate();
    }
    state.controller->beep();
}

inline void handleCubeTerminalLongClick(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        static_cast<CubeTerminalState *>(context)->menu.back();
    }
}

inline void handleCubeTerminalIcon(const SmartCube::MenuItem &item, void *context)
{
    CubeTerminalState &state = *static_cast<CubeTerminalState *>(context);
    if (item.matches(SmartCube::MenuItemKind::Display, "Home"))
    {
        state.targetChannel = SmartCube::ControlCHannels::CH_INIT;
    }
    if (item.matches(SmartCube::MenuItemKind::Display, "Cube"))
    {
        state.targetChannel = SmartCube::ControlCHannels::CH_MAIN;
    }
    else if (item.matches(SmartCube::MenuItemKind::Display, "Menu"))
    {
        state.targetChannel = SmartCube::ControlCHannels::CH_MENU;
    }
    // state.controller->display().showToast(item.label);
}

void *configCubeTerminal(SmartCube::Controller &controller)
{
    static CubeTerminalState state;
    state = CubeTerminalState();
    state.menu.setTabs(CubeTerminal::Tabs, sizeof(CubeTerminal::Tabs) / sizeof(CubeTerminal::Tabs[0]));
    state.menu.setHeaderVisible(true, false);
    state.menu.showItems();
    state.menu.setChangeHandler(handleCubeTerminalIcon, &state);
    controller.registerChannel(SmartCube::ControlCHannels::CH_INIT, 3u);
    return &state;
}

inline bool initCubeTerminal(SmartCube::Controller &controller, void *context)
{
    if (context == nullptr)
    {
        return false;
    }

    CubeTerminalState &state = *static_cast<CubeTerminalState *>(context);
    state.controller         = &controller;

    const SmartCube::BuzzerPacket loadingSound[] = {{900},  {900},  {900},  {1100}, {1300}, {1500}, {1700}, {1900},
                                                    {1700}, {1500}, {1300}, {1100}, {900},  {900},  {900}};
    controller.beep(loadingSound, sizeof(loadingSound) / sizeof(loadingSound[0]));

    SmartCube::ButtonController &buttons = controller.buttons();
    buttons.setClickHandler(SmartCube::ButtonId::Left, handleCubeTerminalClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Middle, handleCubeTerminalClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Right, handleCubeTerminalClick, &state);
    buttons.setLongClickHandler(SmartCube::ButtonId::Middle, handleCubeTerminalLongClick, &state);
    return true;
}

inline SmartCube::ControlCHannels interactiveCubeTerminal(SmartCube::Controller &controller, void *context)
{
    if (context == nullptr)
    {
        return SmartCube::ControlCHannels::CH_INIT;
    }

    SmartCube::Display &display = controller.display();

    display.setTextSize(2);
    display.setCursor(10, 12);
    display.println("SmartCube");
    display.setTextSize(1);
    display.setCursor(42, 30);
    display.println("version");
    display.setCursor(54, 40);
    display.println("2.0");

    CubeTerminalState &state = *static_cast<CubeTerminalState *>(context);
    state.menu.render(controller.display());
    return state.targetChannel;
}
