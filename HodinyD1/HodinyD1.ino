#include "Arduino.h"
#include "MyWifi.h"
#include "WebServer.h"
//#include "D1Mini.h"
#include "MyClock.h"
#include "MyMatrix8x32.h"
#include <ArduinoJson.h>
#include <Ticker.h>

Ticker tickerOSWatch;
#define OSWATCH_RESET_TIME 30
static unsigned long last_loop;

void ICACHE_RAM_ATTR osWatch(void) {
    unsigned long t = millis();
    unsigned long last_run = t - last_loop;
    if(last_run >= (OSWATCH_RESET_TIME * 1000)) {
      // save the hit here to eeprom or to rtc memory if needed
        ESP.restart();  // normal reboot 
        //ESP.reset();  // hard reset
    }
}

const char* ssid = "<wifi>";
const char* password = "<wifi-password>";
const char* name = "D1MiniClock";

MyWifi D1Wifi;
WebServer WebServerD1;

MyClock myClock;
MyMatrix myMatrix;
  
void setup() {
  Serial.begin(115200);
  Serial.println("Main.setup()");
  
  D1Wifi.setup(ssid, password, name);
  
  WebServerD1.setup();

  myClock.setup();
  myMatrix.setup();

  last_loop = millis();
  tickerOSWatch.attach_ms(((OSWATCH_RESET_TIME / 3) * 1000), osWatch);
}

bool dots = true;

String timeLast;
 
void loop() {
  last_loop = millis();
  WebServerD1.loop();

//  server.on(F("/api/text"), HTTP_GET, showText);
  server.on(F("/api/scroll"), HTTP_GET, scrollText);

  String time = myClock.getDate(dots ? F("H:m") : F("H m"));
  myMatrix.show(time);
  
  dots = !dots;
  D1Wifi.loop();

  //yield();  // esp8266 sa zvykne restartovat a tento prikaz pomaha pri rieseni problemu (nie vzdy)
  delay(1000);
}

//void showText(){
//    WebServerD1.setCrossOrigin();
//    DynamicJsonDocument res(512);
//
//    if (server.method() == HTTP_GET || server.method() == HTTP_POST) {
//      String color = server.arg("color");
//      myMatrix.setColor(color);
//      res["color"] = color;
//                  
//      String text = server.arg("text");
//      myMatrix.show(text);
//      res["text"] = text;
//      
//      int delayInt = server.arg("time").toInt();
//      res["time"] = delayInt;
//      delay(delayInt * 1000);
//    }
//    
//    Serial.println(F("Stream..."));
//    String buf;
//    serializeJson(res, buf);
//    server.send(200, F("application/json"), buf);
//    Serial.println(F("done."));
//    Serial.println(buf);
//}

void scrollText(){
    WebServerD1.setCrossOrigin();
    DynamicJsonDocument res(512);

    String text = "";

    if (server.method() == HTTP_GET || server.method() == HTTP_POST) {
      String color = server.arg("color");
      myMatrix.setColor(color);
      res["color"] = color;
      
      text = server.arg("text");
      res["text"] = text;
    }
    
    Serial.println(F("Stream..."));
    String buf;
    serializeJson(res, buf);
    server.send(200, F("application/json"), buf);
    Serial.println(F("done."));
    Serial.println(buf);

    if(text.length() > 0){
      myMatrix.scroll(text);
    }
}
