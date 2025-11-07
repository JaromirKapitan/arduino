#include "Arduino.h"
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266mDNS.h>

class ESP8266Wifi {

  public:
    void setup(const char* ssid, const char* password) {
      Serial.println("ESP8266Wifi.setup()");

      WiFi.mode(WIFI_AP_STA);
      WiFi.setHostname(name);
      Serial.print("ESP8266Wifi: Creating AP ");
      Serial.println(name);
      WiFi.softAP(name, passwd);

      Serial.print("ESP8266Wifi: Connecting to ");
      Serial.println(ssid);
      WiFi.begin(ssid, password);
    }
};
