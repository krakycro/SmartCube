#include <SmartCube.h>

struct CubeMenuState
{
    SmartCube::Controller *controller = nullptr;
    bool shutdownRequested            = false;
};

inline void handleCubeMenuClick(SmartCube::ButtonId button, void *context)
{
    CubeMenuState &state = *static_cast<CubeMenuState *>(context);
    switch (button)
    {
    case SmartCube::ButtonId::Left:
        break;
    case SmartCube::ButtonId::Middle:
        state.shutdownRequested = true;
        state.controller->buzzer().beep();
        break;
    case SmartCube::ButtonId::Right:
        break;
    }
}

inline void handleCubeMenuHold(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        CubeMenuState &state = *static_cast<CubeMenuState *>(context);
    }
}

inline void handleCubeMenuLongClick(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        CubeMenuState &state = *static_cast<CubeMenuState *>(context);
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

    SmartCube::ButtonController &buttons = controller.buttons();
    CubeMenuState &state                 = *static_cast<CubeMenuState *>(context);

    state.controller = &controller;

    buttons.setClickHandler(SmartCube::ButtonId::Left, handleCubeMenuClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Middle, handleCubeMenuClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Right, handleCubeMenuClick, &state);

    buttons.setHoldHandler(SmartCube::ButtonId::Middle, handleCubeMenuHold, &state);
    buttons.setLongClickHandler(SmartCube::ButtonId::Middle, handleCubeMenuLongClick, &state);

    return true;
}

inline SmartCube::ControlCHannels interactiveCubeMenu(SmartCube::Controller &controller, void *context)
{
    if (context == nullptr)
    {
        return SmartCube::ControlCHannels::CH_INIT;
    }
    CubeMenuState &state        = *static_cast<CubeMenuState *>(context);
    SmartCube::Display &display = controller.display();

    display.setTextSize(2);
    display.setCursor(10, 0);
    display.println("Menu");

    if (state.shutdownRequested)
    {
        return SmartCube::ControlCHannels::CH_MAIN;
    }

    return SmartCube::ControlCHannels::CH_MENU;
}
