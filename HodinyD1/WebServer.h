#include <ESP8266WebServer.h>
#include <FS.h>

ESP8266WebServer server(80);

class WebServer {
  public:
    void setup() {
      // Initialize SPIFFS
      if(!SPIFFS.begin()){
        Serial.println("An Error has occurred while mounting SPIFFS");
        return;
      }
      
      server.on("/", HTTP_GET, []() {
        File htmlFile = SPIFFS.open(F("/index.html"), "r");
        server.send(200, F("text/html"), htmlFile.readString());
      });

      // Set not found response
      server.onNotFound(handleNotFound);
      // Start server
      server.begin();
    }

    void loop(){
      server.handleClient();
    }
    
    void setCrossOrigin(){
        server.sendHeader(F("Access-Control-Allow-Origin"), F("*"));
        server.sendHeader(F("Access-Control-Max-Age"), F("600"));
        server.sendHeader(F("Access-Control-Allow-Methods"), F("PUT,POST,GET,OPTIONS"));
        server.sendHeader(F("Access-Control-Allow-Headers"), F("*"));
    };
    
    // Manage not found URL
    static void handleNotFound() {
      String message = "File Not Found\n\n";
      message += "URI: ";
      message += server.uri();
      message += "\nMethod: ";
      message += (server.method() == HTTP_GET) ? "GET" : "POST";
      message += "\nArguments: ";
      message += server.args();
      message += "\n";
      for (uint8_t i = 0; i < server.args(); i++) {
        message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
      }
      server.send(404, "text/plain", message);
    }
};
