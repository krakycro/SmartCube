#include <SmartCube.h>

struct CubeDemoState
{
    float speed               = 0.05f;
    bool rotating             = true;
    bool showVersion          = false;
    SmartCube::Buzzer *buzzer = nullptr;
    bool shutdownRequested    = false;
};

inline void handleCubeDemoClick(SmartCube::ButtonId button, void *context)
{
    CubeDemoState &state = *static_cast<CubeDemoState *>(context);
    switch (button)
    {
    case SmartCube::ButtonId::Left:
        state.speed = -0.05f;
        break;
    case SmartCube::ButtonId::Middle:
        state.showVersion = !state.showVersion;
        break;
    case SmartCube::ButtonId::Right:
        state.speed = 0.05f;
        break;
    }
    state.buzzer->beep();
}

inline void handleCubeDemoLongClick(SmartCube::ButtonId button, void *context)
{
    if (button == SmartCube::ButtonId::Middle)
    {
        CubeDemoState &state = *static_cast<CubeDemoState *>(context);
        state.buzzer->beep(1400);
        state.shutdownRequested = true;
    }
}

inline bool interactiveCubeDemo(SmartCube::Controller &controller)
{
    SmartCube::Display &display          = controller.display();
    SmartCube::ButtonController &buttons = controller.buttons();
    const int cx                         = SmartCubeConfig::ScreenWidth / 2;
    const int cy                         = SmartCubeConfig::ScreenHeight / 2 - 10;
    const int size                       = 14; // small cube
    static float angle                   = 0;
    static CubeDemoState state;
    state.buzzer = &controller.buzzer();

    if (state.shutdownRequested)
    {
        buttons.clearHandlers();
        return false;
    }

    buttons.setClickHandler(SmartCube::ButtonId::Left, handleCubeDemoClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Middle, handleCubeDemoClick, &state);
    buttons.setClickHandler(SmartCube::ButtonId::Right, handleCubeDemoClick, &state);
    buttons.setLongClickHandler(SmartCube::ButtonId::Middle, handleCubeDemoLongClick, &state);

    display.clearDisplay();

    // Draw either image or cube
    if (state.showVersion)
    {
        display.clearDisplay();
        display.setTextSize(2);
        display.setCursor(10, 0);
        display.println("SmartCube");
        display.setTextSize(1);
        display.setCursor(40, 18);
        display.println("version");
        display.setCursor(52, 28);
        display.println("2.0");
        display.drawLine(0, 40, SmartCubeConfig::ScreenWidth, 40, WHITE);
        display.setCursor(0, 44);
        display.println("by besna_shnita");
        display.setCursor(18, 55);
        display.println("tomislav@kopic.hr");
    }
    else
    {
        if (state.rotating)
        {
            angle += state.speed;
        }

        const SmartCube::BatteryStatus battery = SmartCube::readBatteryStatus(controller.settings());
        display.setCursor(0, 55);
        display.print("Battery:");
        display.setCursor(66, 55);
        display.print(battery.voltage, 2);
        display.print("V");
        display.setCursor(98, 55);
        display.print("(");
        display.print(battery.percentage);
        display.print("%");
        display.print(")");

        const float scale = size * 0.65f;
        const float cosA  = cos(angle);
        const float sinA  = sin(angle);
        const float cosB  = cos(angle * 0.7f);
        const float sinB  = sin(angle * 0.7f);
        float x[16], y[16];

        for (int i = 0; i < 16; i++)
        {
            float x4 = (i & 1) ? scale : -scale;
            float y4 = (i & 2) ? scale : -scale;
            float z4 = (i & 4) ? scale : -scale;
            float w4 = (i & 8) ? scale : -scale;

            // Rotate in 4D (X-W and Z-W), then project the tesseract into 3D.
            float rotatedX = x4 * cosA - w4 * sinA;
            float rotatedW = x4 * sinA + w4 * cosA;
            float rotatedZ = z4 * cosB - rotatedW * sinB;
            rotatedW       = z4 * sinB + rotatedW * cosB;
            float factor4D = (3.0f * scale) / (3.0f * scale - rotatedW);
            float x3       = rotatedX * factor4D;
            float y3       = y4 * factor4D;
            float z3       = rotatedZ * factor4D;

            float rotatedX3D = x3 * cosA - z3 * sinA;
            float rotatedZ3D = x3 * sinA + z3 * cosA;
            float factor3D   = 48.0f / (48.0f + rotatedZ3D);
            x[i]             = cx + rotatedX3D * factor3D;
            y[i]             = cy + y3 * factor3D;
        }

        for (int i = 0; i < 16; i++)
        {
            for (int bit = 0; bit < 4; bit++)
            {
                if (!(i & (1 << bit)))
                {
                    int neighbor = i | (1 << bit);
                    display.drawLine(x[i], y[i], x[neighbor], y[neighbor], WHITE);
                }
            }
        }
    }

    return true;
}
