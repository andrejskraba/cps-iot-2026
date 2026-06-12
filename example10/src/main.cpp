#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
 
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";
 
const char* api_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-gemini";   // Gemini API key
 
const int BUTTON_PIN = 18;
 
bool currentState = LOW;
bool previousState = LOW;
 
void askGemini()
{
    WiFiClientSecure client;
    client.setInsecure();     // testing only
    client.setTimeout(120);
 
    HTTPClient https;
 
   const char* GEMINI_MODEL = "gemini-2.5-flash-lite";
 
    String url =
        "https://generativelanguage.googleapis.com/v1beta/models/" +
        String(GEMINI_MODEL) +
        ":generateContent?key=" +
        String(api_key);
 
    if (!https.begin(client, url))
    {
        Serial.println("Unable to connect");
        return;
    }
 
    https.addHeader("Content-Type", "application/json");
    https.setTimeout(30000);
 
    String payload = R"(
    {
        "contents": [
            {
                "parts": [
                    {
                        "text": "Brainstorm one original research idea combining CPS and IoT in exactly one short sentence."
                    }
                ]
            }
        ]
    }
    )";
 
    Serial.println("================================");
    Serial.println("JSON SENT");
    Serial.println("================================");
    Serial.println(payload);
 
    int httpCode = https.POST(payload);
 
    Serial.printf("HTTP code: %d\n", httpCode);
 
    if (httpCode == 200)
    {
        String response = https.getString();
 
        Serial.println("================================");
        Serial.println("RAW RESPONSE");
        Serial.println("================================");
        Serial.println(response);
 
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, response);
 
        if (!error)
        {
            String answer =
                doc["candidates"][0]["content"]["parts"][0]["text"].as<String>();
 
            Serial.println("================================");
            Serial.println("MODEL RESPONSE");
            Serial.println("================================");
            Serial.println(answer);
        }
        else
        {
            Serial.print("JSON parse failed: ");
            Serial.println(error.c_str());
        }
    }
 
    https.end();
}
 
void setup()
{
    Serial.begin(115200);
 
    pinMode(BUTTON_PIN, INPUT);
 
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
 
    WiFi.begin(ssid, password);
 
    Serial.print("Connecting");
 
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
 
    Serial.println();
    Serial.println("WiFi connected");
 
    Serial.println("Press button on GPIO 18 to send Gemini API request.");
}
 
void loop()
{
    currentState = digitalRead(BUTTON_PIN);
 
    if (currentState == HIGH && previousState == LOW)
    {
        Serial.println("Button PRESSED - sending Gemini API request...");
        askGemini();
        delay(300);
    }
 
    if (currentState == LOW && previousState == HIGH)
    {
        Serial.println("Button RELEASED.");
    }
 
    previousState = currentState;
}