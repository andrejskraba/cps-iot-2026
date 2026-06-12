#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
 
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";
 
const char* openai_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-openai";
const char* gemini_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-gemini";
const char* claude_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-claude";
 
const int BUTTON_PIN = 18;
 
bool currentState = LOW;
bool previousState = LOW;
 
String jsonEscape(String s)
{
    s.replace("\\", "\\\\");
    s.replace("\"", "\\\"");
    s.replace("\n", "\\n");
    s.replace("\r", "\\r");
    return s;
}
 
String prompt =
    "ECG data:\n"
    "Heart rate: 85 bpm\n"
    "PR interval: 160 ms\n"
    "QRS duration: 90 ms\n"
    "QTc: 420 ms\n"
    "ST elevation: no\n"
    "ST depression: no\n"
    "T-wave inversion: no\n"
    "Rhythm: regular\n\n"
    "Provide a short ECG interpretation in exactly 3 bullet points. "
    "Do not claim a final medical diagnosis; state that clinical correlation is required.";
 
String safePrompt = jsonEscape(prompt);    
 
String askOpenAI()
{
    WiFiClientSecure client;
    client.setInsecure();
    client.setTimeout(120);
 
    HTTPClient https;
 
    if (!https.begin(client, "https://api.openai.com/v1/responses"))
        return "OpenAI connection failed.";
 
    https.addHeader("Content-Type", "application/json");
    https.addHeader("Authorization", "Bearer " + String(openai_key));
    https.setTimeout(30000);
 
    String payload = R"(
    {
        "model": "gpt-5-nano",
        "reasoning": {
            "effort": "low"
        },
        "text": {
            "verbosity": "low"
        },
        "input": ")" + safePrompt + R"(",
        "max_output_tokens": 300
    }
    )";
 
    int httpCode = https.POST(payload);
 
    if (httpCode != 200)
    {
        String error = "OpenAI HTTP error: " + String(httpCode);
        https.end();
        return error;
    }
 
    String response = https.getString();
    https.end();
 
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
 
    if (error)
        return "OpenAI JSON parse failed.";
 
    JsonArray output = doc["output"];
 
    for (JsonObject item : output)
    {
        JsonArray content = item["content"];
 
        for (JsonObject part : content)
        {
            if (part["text"])
                return part["text"].as<String>();
        }
    }
 
    return "OpenAI: No text found.";
}
 
String askGemini()
{
    WiFiClientSecure client;
    client.setInsecure();
    client.setTimeout(120);
 
    HTTPClient https;
 
    const char* GEMINI_MODEL = "gemini-2.5-flash-lite";
 
    String url =
        "https://generativelanguage.googleapis.com/v1beta/models/" +
        String(GEMINI_MODEL) +
        ":generateContent?key=" +
        String(gemini_key);
 
    if (!https.begin(client, url))
        return "Gemini connection failed.";
 
    https.addHeader("Content-Type", "application/json");
    https.setTimeout(30000);
 
    String payload = R"(
    {
        "contents": [
            {
                "parts": [
                    {
                        "text": ")" + safePrompt + R"("
                    }
                ]
            }
        ]
    }
    )";
 
    int httpCode = https.POST(payload);
 
    if (httpCode != 200)
    {
        String error = "Gemini HTTP error: " + String(httpCode);
        https.end();
        return error;
    }
 
    String response = https.getString();
    https.end();
 
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
 
    if (error)
        return "Gemini JSON parse failed.";
 
    return doc["candidates"][0]["content"]["parts"][0]["text"].as<String>();
}
 
String askClaude()
{
    WiFiClientSecure client;
    client.setInsecure();
    client.setTimeout(120);
 
    HTTPClient https;
 
    const char* CLAUDE_MODEL = "claude-haiku-4-5";
 
    if (!https.begin(client, "https://api.anthropic.com/v1/messages"))
        return "Claude connection failed.";
 
    https.addHeader("Content-Type", "application/json");
    https.addHeader("x-api-key", String(claude_key));
    https.addHeader("anthropic-version", "2023-06-01");
    https.setTimeout(30000);
 
    String payload = R"(
    {
        "model": ")" + String(CLAUDE_MODEL) + R"(",
        "max_tokens": 300,
        "messages": [
            {
                "role": "user",
                "content": ")" + safePrompt + R"("
            }
        ]
    }
    )";
 
    int httpCode = https.POST(payload);
 
    if (httpCode != 200)
    {
        String response = https.getString();
        https.end();
        return "Claude HTTP error: " + String(httpCode) + "\n" + response;
    }
 
    String response = https.getString();
    https.end();
 
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
 
    if (error)
        return "Claude JSON parse failed.";
 
    return doc["content"][0]["text"].as<String>();
}
 
void callAllAPIs()
{
    Serial.println("Calling OpenAI...");
    String openaiAnswer = askOpenAI();
 
    Serial.println("Calling Gemini...");
    String geminiAnswer = askGemini();
 
    Serial.println("Calling Claude...");
    String claudeAnswer = askClaude();
 
    Serial.println();
    Serial.println("================================");
    Serial.println("OpenAI");
    Serial.println("================================");
    Serial.println(openaiAnswer);
 
    Serial.println();
    Serial.println("================================");
    Serial.println("Gemini");
    Serial.println("================================");
    Serial.println(geminiAnswer);
 
    Serial.println();
    Serial.println("================================");
    Serial.println("Claude");
    Serial.println("================================");
    Serial.println(claudeAnswer);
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
    Serial.println("Press button on GPIO 18 to call OpenAI, Gemini, and Claude.");
}
 
void loop()
{
    currentState = digitalRead(BUTTON_PIN);
 
    if (currentState == HIGH && previousState == LOW)
    {
        Serial.println("Button PRESSED - calling all three APIs...");
        callAllAPIs();
        delay(300);
    }
 
    if (currentState == LOW && previousState == HIGH)
    {
        Serial.println("Button RELEASED.");
    }
 
    previousState = currentState;
}
