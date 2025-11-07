#include "D1Mini.h"

#include "MyWifi.h"
const char* ssid = "<wifi>";
const char* password = "<wifi-password>";
const char* name = "D1MiniClock";
MyWifi D1Wifi;


#include "MyClock.h"
MyClock myClock;

/**************************************************************************/
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for SSD1306 display connected using software SPI (default case):
#define OLED_MOSI  D7
#define OLED_CLK   D5
#define OLED_DC    D2
#define OLED_CS    D8
#define OLED_RESET D1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,
  OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);

void setup() {
  Serial.begin(115200);
  Serial.println("Init ...");

  D1Wifi.setup(ssid, password, name);
  
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  myClock.setup();


  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(16, 16);
  display.println("Starting ...");
  display.display(); 
  delay(1000);

}

void loop() {
  Serial.println("Tick");
  String time = myClock.getDate(F("H:m:s"));
  Serial.println(time);
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.println(time);
  display.display(); 
  
  yield();  // esp8266 sa zvykne restartovat a tento prikaz pomaha pri rieseni problemu (nie vzdy)
  delay(1000);
}
