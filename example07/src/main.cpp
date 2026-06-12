#include <Arduino.h>
 
const int BUTTON_PIN = 18;
 
bool currentState = LOW;
bool previousState = LOW;
 
void setup()
{
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT);
 
    Serial.println("Button test started.");
}
 
void loop()
{
    currentState = digitalRead(BUTTON_PIN);
 
    if (currentState == HIGH && previousState == LOW)
    {
        Serial.println("Button PRESSED.");
    }
 
    if (currentState == LOW && previousState == HIGH)
    {
        Serial.println("Button RELEASED.");
    }
 
    previousState = currentState;
 
    delay(50);   // simple debounce
}
