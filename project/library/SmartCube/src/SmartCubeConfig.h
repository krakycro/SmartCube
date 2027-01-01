#pragma once

#include <Adafruit_SSD1306.h>
#include <Arduino.h>

namespace SmartCubeConfig
{
// General INI configuration
static constexpr uint8_t OledContrast              = 50;
static constexpr uint8_t OledColor                 = 1;
static constexpr uint8_t DisplayRefreshFrequencyHz = 60;
static constexpr uint32_t TestVariable             = 10;

// Display configuration
static constexpr uint8_t ScreenWidth    = 128;
static constexpr uint8_t ScreenHeight   = 64;
static constexpr int8_t OledResetPin    = -1;
static constexpr uint8_t OledI2cAddress = 0x3C;
static constexpr uint8_t OledRotation   = 2;
static constexpr uint8_t TextColor      = 1;
static constexpr uint8_t TextBgColor    = 0;
static constexpr GFXfont *TextFont      = nullptr;
static constexpr uint8_t TextSize       = 1;
static constexpr uint8_t TextBoxWidth   = 12;
static constexpr uint8_t TextBoxHeight  = 10;
// Menu configuration
static constexpr uint8_t MenuVisibleItemCount = 4;
static constexpr uint8_t MenuTabIndicatorSize = 5;
static constexpr uint8_t MenuTabIndicatorGap  = 2;
static constexpr uint8_t MenuTextMaxLength    = 20;
static constexpr uint8_t MenuLineSpacing      = 5;
// Toast configuration
static constexpr uint8_t ToastColor                   = TextColor;
static constexpr uint8_t ToastBgColor                 = TextBgColor;
static constexpr GFXfont *ToastFont                   = nullptr;
static constexpr uint8_t ToastSize                    = 1;
static constexpr uint8_t ToastColorInverted           = 0;
static constexpr unsigned long ToastDefaultDurationMs = 1000UL;
static constexpr uint8_t ToastHorizontalPadding       = 8;
static constexpr uint8_t ToastVerticalPadding         = 5;
static constexpr uint8_t ToastVerticalOffset          = 6;
static constexpr uint8_t ToastScreenMargin            = 4;
// I2C configuration
static constexpr uint32_t I2cClockHz                    = 400000UL;
static constexpr unsigned long DisplayPollIntervalMs    = 1;
static constexpr uint8_t DisplayBeginAttempts           = 3;
static constexpr unsigned long DisplayBeginRetryDelayMs = 250;
// Buzzer configuration
static constexpr unsigned long SettingsLogMessageDurationMs = 250;
static constexpr unsigned long SettingsSaveStatusDurationMs = 100;
static constexpr unsigned long SettingsScreenDurationMs     = 1000;
static constexpr unsigned long SerialSettingsUploadBaudRate = 115200;
static constexpr uint8_t BuzzerQueueSize                    = 64;
static constexpr uint8_t BuzzerQueueThreshold               = 5;
static constexpr unsigned long BuzzerPacketDurationMs       = 50;
static constexpr unsigned long BuzzerPacketOverlapMs        = 30;
// WiFi configuration
static constexpr size_t SerialSettingsUploadMaxBytes         = 240;
static constexpr unsigned long SerialSettingsUploadTimeoutMs = 10000;
static constexpr uint8_t BeginFailureBeepCount               = 3;
static constexpr unsigned long BeginFailureBeepPauseMs       = 200;
static constexpr unsigned int BeginFailureBeepFrequencyHz    = 700;
static constexpr unsigned long BeginFailureBeepDurationMs    = 150;
// Button configuration
static constexpr uint8_t ButtonLeftPin             = D6;
static constexpr uint8_t ButtonMiddlePin           = D7;
static constexpr uint8_t ButtonRightPin            = D8;
static constexpr uint8_t ButtonPressedLevel        = HIGH;
static constexpr int ButtonInputMode               = INPUT;
static constexpr unsigned long ButtonDebounceMs    = 20;
static constexpr unsigned long ButtonHoldHandlerMs = 200;
static constexpr unsigned long ButtonLongClickMs   = 400;
// Buzzer configuration
static constexpr char BuzzerName[] = "buzzer";
namespace Buzzer
{
static constexpr uint8_t BuzzerPin            = D3;
static constexpr unsigned int BeepFrequencyHz = 1000;
static constexpr unsigned long BeepDurationMs = 100;
static constexpr bool BeepMuted               = false;
} // namespace Buzzer
// Battery configuration
static constexpr uint8_t BatteryAdcPin            = A0;
static constexpr float BatteryAdcMaximum          = 1023.0f;
static constexpr float BatteryAdcReferenceVoltage = 3.3f;
static constexpr float BatteryDividerTopOhms      = 220000.0f;
static constexpr float BatteryDividerBottomOhms   = 56000.0f;
static constexpr float BatteryVoltageMaximum      = 4.1f;
static constexpr float BatteryVoltageMinimum      = 3.0f;

// Static assert checks
static_assert(ButtonHoldHandlerMs > 0 && ButtonHoldHandlerMs < ButtonLongClickMs,
              "ButtonHoldHandlerMs must be nonzero and less than ButtonLongClickMs");

} // namespace SmartCubeConfig
