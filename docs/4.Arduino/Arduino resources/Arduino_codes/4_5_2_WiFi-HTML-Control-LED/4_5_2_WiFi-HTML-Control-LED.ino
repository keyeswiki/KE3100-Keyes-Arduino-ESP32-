#include <WiFi.h>
#include <WebServer.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";

WebServer server(80);

uint8_t LED_Pin = 27; 
bool LED_State = false; 

void setup() {
  Serial.begin(9600); 
  delay(100);
  pinMode(LED_Pin, OUTPUT);
 
  Serial.println("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("");
  delay(500);
  Serial.println("WiFi connected..!");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  server.on("/", handle_OnConnect);   
  server.on("/LED_ON", handle_LED_ON); 
  server.on("/LED_OFF", handle_LED_OFF); 
  server.onNotFound(handle_NotFound); 

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  if (LED_State) {
    digitalWrite(LED_Pin, HIGH); 
  } else {
    digitalWrite(LED_Pin, LOW); 
  }
}

void handle_OnConnect() {
  LED_State = false;
  Serial.println("GPIO27 Status: OFF");
  server.send(200, "text/html", SendHTML(LED_State));
}

void handle_LED_ON() {
  LED_State = true; 
  Serial.println("GPIO27 Status: ON"); 
  server.send(200, "text/html", SendHTML(LED_State));
}

void handle_LED_OFF() {
  LED_State = false;
  Serial.println("GPIO27 Status: OFF"); 
  server.send(200, "text/html", SendHTML(LED_State)); 
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found"); 
}

String SendHTML(uint8_t LEDState) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>LED Control</title>\n";
  ptr += "<style>html {font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
  ptr += ".button {display: block;width: 80px;background-color: #3498db;border: none;color: white;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #3498db;}\n";
  ptr += ".button-on:active {background-color: #2980b9;}\n";
  ptr += ".button-off {background-color: #34495e;}\n";
  ptr += ".button-off:active {background-color: #2c3e50;}\n";
  ptr += "p {font-size: 14px;color: #888;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<h1>ESP32 Web Server</h1>\n";
  ptr += "<h3>Using Station(STA) Mode</h3>\n";

  if (LEDState) {
    ptr += "<p>LED State: ON</p><a class=\"button button-off\" href=\"/LED_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>LED State: OFF</p><a class=\"button button-on\" href=\"/LED_ON\">ON</a>\n";
  }

  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;
}