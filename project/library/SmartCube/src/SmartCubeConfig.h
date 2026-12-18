#pragma once

#include <Arduino.h>

namespace SmartCubeConfig
{

static constexpr uint8_t ScreenWidth                         = 128;
static constexpr uint8_t ScreenHeight                        = 64;
static constexpr int8_t OledResetPin                         = -1;
static constexpr uint8_t OledI2cAddress                      = 0x3C;
static constexpr uint8_t OledRotation                        = 2;
static constexpr uint8_t OledContrast                        = 200;
static constexpr uint32_t I2cClockHz                         = 400000UL;
static constexpr uint8_t DisplayRefreshFrequencyHz           = 20;
static constexpr unsigned long DisplayRefreshIntervalMs      = 1000UL / DisplayRefreshFrequencyHz;
static constexpr unsigned long DisplayPollIntervalMs         = 1;
static constexpr uint8_t DisplayBeginAttempts                = 3;
static constexpr unsigned long DisplayBeginRetryDelayMs      = 250;
static constexpr unsigned long SettingsLogMessageDurationMs  = 250;
static constexpr unsigned long SettingsSaveStatusDurationMs  = 200;
static constexpr unsigned long SettingsScreenDurationMs      = 1000;
static constexpr unsigned long SerialSettingsUploadBaudRate  = 115200;
static constexpr size_t SerialSettingsUploadMaxBytes         = 240;
static constexpr unsigned long SerialSettingsUploadTimeoutMs = 10000;
static constexpr uint8_t BeginFailureBeepCount               = 3;
static constexpr unsigned long BeginFailureBeepPauseMs       = 200;

static constexpr uint8_t ButtonLeftPin           = D6;
static constexpr uint8_t ButtonMiddlePin         = D7;
static constexpr uint8_t ButtonRightPin          = D8;
static constexpr uint8_t ButtonPressedLevel      = HIGH;
static constexpr int ButtonInputMode             = INPUT;
static constexpr unsigned long ButtonDebounceMs  = 20;
static constexpr unsigned long ButtonLongClickMs = 2000;

static constexpr uint8_t BuzzerPin            = D3;
static constexpr unsigned int BeepFrequencyHz = 1000;
static constexpr unsigned long BeepDurationMs = 100;

static constexpr uint8_t BatteryAdcPin            = A0;
static constexpr float BatteryAdcMaximum          = 1023.0f;
static constexpr float BatteryAdcReferenceVoltage = 3.3f;
static constexpr float BatteryDividerTopOhms      = 220000.0f;
static constexpr float BatteryDividerBottomOhms   = 56000.0f;
static constexpr float BatteryVoltageMaximum      = 4.1f;
static constexpr float BatteryVoltageMinimum      = 3.0f;

} // namespace SmartCubeConfig
