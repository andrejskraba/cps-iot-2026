#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"


// WiFi credentials
const char* ssid = "my-wifi-ssid";
const char* password = "my-wifi-password";


// port 80 is default port to serve html page
WebServer server(80); // object of the WebServer Class, 80 is default port


uint8_t LED1pin = 2; // 8-bit integer variable
bool LED1status = LOW;


const char HTML0[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>esp32</title>
</head>
<body>
    <h2>Command for turning off the LED received.</h2>
</body>
</html>
)rawliteral";


const char HTML1[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>esp32</title>
</head>
<body>
    <h2>Command for turning on the LED received.</h2>
</body>
</html>
)rawliteral";


const char HTML3[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>esp32</title>
</head>
<body>
    <h2>HTTP server started. In the browser, you should write: http://192.168.1.95/1 or http://192.168.1.95/0, i.e. /1 or /0 at the end </h2>
</body>
</html>
)rawliteral";


// here we should determine, what should happen if the user
// enters the root address of our web server on esp32 module
// e.g. http://192.168.1.95/
void handle_root(){ // if server gets the request
  server.send(200, "text/html", HTML3);
  // the server sends the response to the client
  // the response is String "Hello world...
  // code 200 is success - ok
}


void handle_led1on(){
  LED1status = HIGH;
  Serial.println("GPIO2 Status: ON");
  server.send(200, "text/html", HTML1); // as the response, we return to the client webpage HTML1
}


void handle_led1off(){
  LED1status = LOW;
  Serial.println("GPIO2 Status: OFF");
  server.send(200, "text/html", HTML0); // as the response, we return to the client webpage HTML0
}


void handle_NotFound(){ // in the case, that the web page could not be found on the server
  server.send(200, "text/html", "Page not found on esp32 server."); // we inform the client, that the page that he/she requested was not found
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
  server.on("/1", handle_led1on); // if the client in Chrome writes /1, the function handle_led1on will be triggered
  server.on("/0", handle_led1off); // if the client in Chrome writes /0, the function handle_led1off will be triggered
  server.onNotFound(handle_NotFound); // in the case, that the web page is not found, we trigger the NotFound handler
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


  if(LED1status){
    digitalWrite(LED1pin, HIGH);
  }
  else{
    digitalWrite(LED1pin, LOW);
  }
}
