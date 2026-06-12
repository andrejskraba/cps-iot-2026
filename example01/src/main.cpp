#include <Arduino.h>

void setup() {
  // put your setup code here, to run once:
  pinMode(2, OUTPUT); // Set GPIO2 as an output pin - builtin LED on most ESP32 boards
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(2, HIGH); // Turn the LED on
  delay(500);           // Wait for 1 second
  digitalWrite(2, LOW);  // Turn the LED off
  delay(500);           // Wait for 1 second
}
