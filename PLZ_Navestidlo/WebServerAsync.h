#include <FS.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <AsyncElegantOTA.h>

AsyncWebServer server(80);

class WebServer {
  private:
    const char* ota_name = "admin";
    const char* ota_passwd = "e2F0J4pD";
    MDNSResponder mdns;

  public:
    void setup() {
      Serial.println("WebServer.setup()");

      // Initialize SPIFFS
      if (!SPIFFS.begin()) {
        Serial.println("WebServer: An Error has occurred while mounting SPIFFS");

        while (true) {
          digitalWrite(LED_BUILTIN, digitalRead(LED_BUILTIN));
          delay(200);
        }

        return;
      }

      server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
        File htmlFile = SPIFFS.open(F("/index.html"), "r");
        request->send(200, F("text/html"), htmlFile.readString());
      });

      AsyncElegantOTA.begin(&server, ota_name, ota_passwd);    // Start AsyncElegantOTA

      // Set not found response
      server.onNotFound([](AsyncWebServerRequest * request) {
        request->send(404, "text/plain", "404 Not Found");
      });

      if (mdns.begin(name, WiFi.localIP())) {
        Serial.println("WebServer: mdns started");
      }
      // Start server
      server.begin();

      mdns.addService("http", "tcp", 80);
    }
};
