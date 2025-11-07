#include "Arduino.h"
#include "MyWifi.h"
#include "WebServer.h"
//#include "D1Mini.h"
#include "Light.h"
#include <ArduinoJson.h>
 
const char* ssid = "<wifi-name>";
const char* password = "<wifi-password>";
const char* name = "D1Mini";


MyWifi D1Wifi;
WebServer WebServerD1;

Light lights[4] = {
  Light("1",D1),
  Light("2",D2),
  Light("3",D3),
  Light("4",D4)
};

void setLights() {
    WebServerD1.setCrossOrigin();
    DynamicJsonDocument res(512);

    if (server.method() == HTTP_POST || server.method() == HTTP_GET) {
      for (Light &light : lights){
        int valueInt = server.arg(light.getName()).toInt();
        res[light.getName()] = valueInt;
        light.setState(valueInt);
      }
    }
    
    Serial.println(F("Stream..."));
    String buf;
    serializeJson(res, buf);
    server.send(200, F("application/json"), buf);
    Serial.println(F("done."));
    Serial.println(buf);
}
  
void setup(void) {
  Serial.begin(115200);
  Serial.println("Main.setup()");
  
  D1Wifi.setup(ssid, password, name);

  server.on(F("/api/lights"), HTTP_POST, setLights);
  server.on(F("/api/lights"), HTTP_GET, setLights);
  
  WebServerD1.setup();
  
  for (Light &light : lights){
    light.off();
  }

}
 
void loop(void) {
  WebServerD1.loop();

  for (Light &light : lights){
    light.loop();
  }
}
