#include <Arduino.h>
#include <WiFi.h>

// WiFi credentials
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200); // Start the serial communication at 115200 baud rate

  WiFi.begin(ssid, password); // Connect to the Wi-Fi network

  while(WiFi.status() != WL_CONNECTED) { // Wait until the connection is established
    delay(500); // Wait for 500 milliseconds before checking the connection status again
    Serial.print("Connecting to WiFi..."); 
  }

  Serial.println("Connected to WiFi");
  Serial.print("IP Address of esp32 module: ");
  Serial.println(WiFi.localIP()); // Print the local IP address assigned to the ESP32 module
    
  // indicator for succesfull transfer of the programm to the ESP32 module
  pinMode(2, OUTPUT); // Set GPIO2 as an output pin - builtin LED on most ESP32 boards

  digitalWrite(2, HIGH); // Turn the LED on
  delay(500);           // Wait for 1/2 second
  digitalWrite(2, LOW);  // Turn the LED off
  delay(500);           // Wait for 1/2 second
  digitalWrite(2, HIGH); // Turn the LED on
  delay(500);           // Wait for 1/2 second
  digitalWrite(2, LOW);  // Turn the LED off
  delay(500);           // Wait for 1/2 second
}

void loop() {
  // put your main code here, to run repeatedly:

}
