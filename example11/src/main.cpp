#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
 
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";
 
const char* api_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-claude";   // Claude / Anthropic API key
 
const int BUTTON_PIN = 18;
 
bool currentState = LOW;
bool previousState = LOW;
 
void askClaude()
{
    WiFiClientSecure client;
    client.setInsecure();     // testing only
    client.setTimeout(120);
 
    HTTPClient https;
 
    const char* CLAUDE_MODEL = "claude-haiku-4-5";
 
    String url = "https://api.anthropic.com/v1/messages";
 
    if (!https.begin(client, url))
    {
        Serial.println("Unable to connect");
        return;
    }
 
    https.addHeader("Content-Type", "application/json");
    https.addHeader("x-api-key", String(api_key));
    https.addHeader("anthropic-version", "2023-06-01");
    https.setTimeout(30000);
 
    String payload = R"(
    {
        "model": ")" + String(CLAUDE_MODEL) + R"(",
        "max_tokens": 300,
        "messages": [
            {
                "role": "user",
                "content": "Brainstorm one original research idea combining CPS and IoT in exactly one short sentence."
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
                doc["content"][0]["text"].as<String>();
 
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
    else
    {
        Serial.printf("Request failed: %s\n",
                      https.errorToString(httpCode).c_str());
 
        String response = https.getString();
 
        Serial.println("================================");
        Serial.println("ERROR RESPONSE");
        Serial.println("================================");
        Serial.println(response);    
 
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
 
    Serial.println("Press button on GPIO 18 to send Claude API request.");
}
 
void loop()
{
    currentState = digitalRead(BUTTON_PIN);
 
    if (currentState == HIGH && previousState == LOW)
    {
        Serial.println("Button PRESSED - sending Claude API request...");
        askClaude();
        delay(300);
    }
 
    if (currentState == LOW && previousState == HIGH)
    {
        Serial.println("Button RELEASED.");
    }
 
    previousState = currentState;
}
