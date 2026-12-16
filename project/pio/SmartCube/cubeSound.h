#include <Adafruit_SSD1306.h> // Include the Adafruit library for the SSD1306 OLED display
#include <Arduino.h>          // Include the core Arduino library

void beep(int buzz) {
    tone(PIN_BUZZER, buzz,
         100);          // Generate a tone on the buzzer at the specified frequency for 100 ms
    delay(100);         // Wait for the tone to finish playing
    noTone(PIN_BUZZER); // Stop the tone on the buzzer
}