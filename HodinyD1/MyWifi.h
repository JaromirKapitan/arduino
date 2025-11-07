#include "Arduino.h"
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266mDNS.h>

WiFiClient client;

class MyWifi {
  public:
    void setup(const char* ssid, const char* password, const char* name) {
      
      Serial.println("MyWifi.setup()");
      Serial.print("Connecting to ");
      Serial.println(ssid);
      
      WiFi.mode(WIFI_STA);
      WiFi.begin(ssid, password);
      Serial.println("");
     
      // Wait for connection
      while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
      }
      Serial.println("");
      Serial.print("Connected to ");
      Serial.println(ssid);
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
     
      // Activate mDNS this is used to be able to connect to the server
      // with local DNS hostmane esp8266.local
      if (MDNS.begin(name)) {
        Serial.println("MDNS responder started");
      }
     
      Serial.println("HTTP server started");
    }

    void loop(){
//      client.flush();
      while(client.connected() && client.available() > 0){
        client.read();
      }
    }
};
