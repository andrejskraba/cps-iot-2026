#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"


// WiFi credentials
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";


// port 80 is default port to serve html page
WebServer server(80); // object of the WebServer Class, 80 is default port


const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>esp32</title>
</head>
<body>
    <h1>Hello world from the Andrej's esp32 module, this time we have a web page.</h1>
</body>
</html>
)rawliteral";


// here we should determine, what should happen if the user
// enters the root address of our web server on esp32 module
// e.g. http://192.168.1.95/
void handle_root(){ // if server gets the request
  server.send(200, "text/html", HTML);
  // the server sends the response to the client
  // the response is String "Hello world...
  // code 200 is success - ok
}


void setup() {


  Serial.begin(115200);


  WiFi.begin(ssid, password); // start WiFi


  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.println("Connecting to the WiFi network...");
  }


  Serial.println("The connection to the WiFi network is established.");
  Serial.print("IP address of esp32 module: ");
  Serial.println(WiFi.localIP());


  server.on("/", handle_root); // here we declare, what should
  // happen, if the root request "/" is intercepted on the server
  server.begin(); // start the web server on esp32
  Serial.print("HTTP server is started, write an IP to the browser.");
  delay(500);


  // put your setup code here, to run once:
  // this is just an indicator, that the code has been transfered
  // to the esp32 module
  pinMode(2, OUTPUT); // pin no. 2 as output
  digitalWrite(2, HIGH);
  delay(750); // delay of 750ms
  digitalWrite(2, LOW);
  delay(750); // delay of 750ms
  digitalWrite(2, HIGH);
  delay(750); // delay of 750ms
  digitalWrite(2, LOW);
  delay(750); // delay of 750ms
}


void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient(); // monitoring the clients and listen
                         // to their requests
}
