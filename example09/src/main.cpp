#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
 
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";
 
// OpenAI API key
const char* api_key = "p-u-t--y-o-u-r-s--a-p-i--k-e-y--h-e-r-e-openai";
 
const int BUTTON_PIN = 18;
 
bool currentState = LOW;
bool previousState = LOW;
 
void askOpenAI()
{
    WiFiClientSecure client; // The client performs a TLS handshake with the remote server | The server presents its certificate. | The ESP32 verifies the certificate (depending on how you configure it). | If verification succeeds, an encrypted communication channel is established. | Data sent through the client is automatically encrypted and decrypted.
    client.setInsecure();    // testing only - Encrypt the communication, but trust any certificate the server presents.
    client.setTimeout(120);  // maximum amount of time that the client will wait for data during read operations before giving up
 
    HTTPClient https;
 
    if (!https.begin(client, "https://api.openai.com/v1/responses")) // https.begin() returns true if the connection was successfully established, false otherwise
    {
        Serial.println("Unable to connect");
        return;
    }
 
    https.addHeader("Content-Type", "application/json"); // adds an HTTP header to the request that will be sent to the server
    https.addHeader("Authorization", "Bearer " + String(api_key)); // Adds the HTTP header "Authorization: Bearer <API key>" to authenticate the request, e.g., "Authorization: Bearer sk-proj-abc123..."
    https.setTimeout(30000); // milliseconds to wait for the server to respond to the request before giving up. This is important to prevent the client from hanging indefinitely if the server is slow or unresponsive.
 
    const char* domains[] = { // possible application domains used to diversify brainstorming prompts
        "healthcare",
        "agriculture",
        "manufacturing",
        "education",
        "tourism"
    };
 
    const char* technologies[] = { // possible technologies randomly combined with CPS and IoT
        "digital twins",
        "federated learning",
        "edge AI",
        "robotics",
        "LLMs"
    };
 
    String prompt =
        "Brainstorm one original research idea combining CPS, IoT, and " +
        String(technologies[random(5)]) + // randomly select one technology from the technologies array
        " for applications in " +
        String(domains[random(5)]) + // randomly select one application domain from the domains array
        ". The idea should be feasible and expressed in exactly one, very short sentence."; // dynamically generated brainstorming prompt
 
    // // R"()" - raw string literal, enables readable input instead of: String payload = "{" "\"model\":\"gpt-5-nano\","... using escape characters
    String payload = R"(
    {
        "model": "gpt-5-nano",
        "reasoning": {
            "effort": "minimal"
        },
        "text": {
            "verbosity": "low"
        },
        "input": ")" + prompt + R"(",
        "max_output_tokens": 300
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
        String response = https.getString(); // Reads the response body from the server as a String. | This function should be called after receiving a successful HTTP response (e.g., after https.POST() returns a positive HTTP code). | The response is typically in JSON format for APIs like OpenAI, and it contains the data returned by the server based on the request sent.
 
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, response); // Take the JSON text stored in response and convert it into a structured object (responseDoc) that C++ code can navigate easily
 
        if (!error) // printout of the json structure of the response from the server
        {
            JsonArray output = doc["output"];
 
            for (JsonObject item : output)
            {
                JsonArray content = item["content"];
 
                for (JsonObject part : content)
                {
                    if (part["text"])
                    {
                        Serial.println("================================");
                        Serial.println("MODEL RESPONSE");
                        Serial.println("================================");
                        Serial.println(part["text"].as<String>());
                    }
                }
            }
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
 
    while (WiFi.status() != WL_CONNECTED) // WL WiFi library status code for "connected to a WiFi network"
    {
        delay(500);
        Serial.print(".");
    }
 
    Serial.println();
    Serial.println("WiFi connected");
 
    Serial.println("Press button on GPIO 18 to send API request.");
}
 
void loop()
{
 
    currentState = digitalRead(BUTTON_PIN);
 
    if (currentState == HIGH && previousState == LOW) // detect LOW -> HIGH transition (button press event)
    {
        Serial.println("Button PRESSED - sending API request...");
        askOpenAI();
        delay(300);
    }
 
    if (currentState == LOW && previousState == HIGH) // detect HIGH -> LOW transition (button release event)
    {
        Serial.println("Button RELEASED.");
    }
 
    previousState = currentState; // store current button state for comparison during the next iteration
 
}
