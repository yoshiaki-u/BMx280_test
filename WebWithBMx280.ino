// BME280/BMP280 test program 
// Using BMx280 Library & sample program https://github.com/PTSolns/BMx280
//
#include <Wire.h>
#include <BMx280.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define SDA (0)
#define SCL (2)
#define WIFISSID "aterm-cf428b-5p"
#define WIFIPASS "2a0c7a0185d99"

const uint8_t  I2C_ADDR      = 0x76;     // Default address
const unsigned POLL_MS       = 2000;     // [mS] How often to read sensor
const float    SEA_LEVEL_HPA = 1013.25f;

ESP8266WebServer server(80); 
BMx280 bmx;

void web_handler() {
  String html, result;
  float T, P_hPa, H;

  if (bmx.read280(T, P_hPa, H)) {
    result = "T=" + String(T,2) + " °C  ";
    if (bmx.hasHumidity()) {
      result += "H="+ String(H,1) + " %  ";
    }
    result += "P=" + String(P_hPa,2) + " hPa<br>" + "Alt=" + String(bmx.readAltitude(SEA_LEVEL_HPA),1) + " m";
    
    Serial.print("T="); 
    Serial.print(T,2); 
    Serial.print(" °C  ");
    if (bmx.hasHumidity()) { 
      Serial.print("H="); 
      Serial.print(H,1); 
      Serial.print(" %  "); 
    }
    Serial.print("P="); 
    Serial.print(P_hPa,2); 
    Serial.print(" hPa  ");
    Serial.print("Alt="); 
    Serial.print(bmx.readAltitude(SEA_LEVEL_HPA),1); 
    Serial.println(" m");
  } else {
    result = "";
  }
  //HTML記述
  html = "<!DOCTYPE html>";
  html += "<html lang='ja'>";
  html += "<meta charset=\"utf-8\">";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">";
  html += "<head>";
  html += "<title>sensor status ,  output</title>";
  html += "<meta http-equiv=\"refresh\" content=\"2\">";
  html += "</head>";
  html += "<body>";
  html += result;
  html += "</body>";
  html += "</html>";
  html += "";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  Serial.print("");

  WiFi.begin(WIFISSID, WIFIPASS);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.print("Connected, IP address: ");
  Serial.println(WiFi.localIP());

  Wire.begin(SDA,SCL);
  if (!bmx.beginI2C(I2C_ADDR)) { 
    Serial.println("BMx280 not found"); 
    while(1){} 
  }
  bmx.setSampling(1,1,1, 0,0, BMx280::MODE_NORMAL); 
  Serial.print("chipID=0x"); Serial.println(bmx.chipID(), HEX);
  Serial.print("hasHumidity="); Serial.println(bmx.hasHumidity());
  Serial.println("I2C Continuous");
  server.on("/", web_handler);
  server.begin();
  Serial.println("WebServer start");
}

void loop() {
  server.handleClient();
}
