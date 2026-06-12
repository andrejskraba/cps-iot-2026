#include <Arduino.h>
 
const int BUTTON_PIN = 18;
 
void setup()
{
    Serial.begin(115200);
 
    // External 10 kΩ pull-down resistor is already connected
    pinMode(BUTTON_PIN, INPUT);
 
    Serial.println("Button test started.");
    Serial.println("Press the button connected to GPIO18.");
}
 
void loop()
{
    int currentButtonState = digitalRead(BUTTON_PIN);
 
    if (currentButtonState == HIGH)
    {
        Serial.println("Button PRESSED");
    }
    else
    {
        Serial.println("Button RELEASED");
    }
 
    delay(100);
}
