// BME280/BMP280 test program 
// Using BMx280 Library & sample program https://github.com/PTSolns/BMx280
//
#include <Wire.h>
#include <BMx280.h>
#define SDA (0)
#define SCL (2)

const uint8_t  I2C_ADDR      = 0x76;     // Default address
const unsigned POLL_MS       = 2000;     // [mS] How often to read sensor
const float    SEA_LEVEL_HPA = 1013.25f;

BMx280 bmx;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA,SCL);
  if (!bmx.beginI2C(I2C_ADDR)) { 
    Serial.println("BMx280 not found"); 
    while(1){} 
  }
  bmx.setSampling(1,1,1, 0,0, BMx280::MODE_NORMAL); 
  Serial.print("chipID=0x"); Serial.println(bmx.chipID(), HEX);
  Serial.print("hasHumidity="); Serial.println(bmx.hasHumidity());
  Serial.println("I2C Continuous");
}

void loop() {
float T, P_hPa, H;
  
  if (bmx.read280(T, P_hPa, H)) {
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
  }
  delay(POLL_MS);
}
