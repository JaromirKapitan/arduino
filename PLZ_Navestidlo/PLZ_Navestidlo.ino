#include "ESP8266Mini.h"
#include "config.h"

#include "Arduino.h"
#include "ESP8266Wifi.h"
#include "WebServerAsync.h"
#include "PLZ_TimeSchedule.h"
#include "RtcDS3231.h"

ESP8266Wifi D1Wifi;
WebServer WebServerD1;
PlzTimeSchedule Schedule;
RtcDS3231 RtcDSClock;

// ====================================================================
void getTime(AsyncWebServerRequest * request) {
  String date = RtcDSClock.getDate(dateFormat);
  request->redirect("/?date=" + date);
}

void setTimeFromNTP(AsyncWebServerRequest * request) {
  RtcDSClock.setTimeFromNTP();
  getTime(request);
}

void setTime(AsyncWebServerRequest * request) {
  int epochTime = request->arg("epochTime").toInt();
  RtcDSClock.setTime(epochTime);
  getTime(request);
}

void setLight(AsyncWebServerRequest * request) {
  int whiteMode = request->arg("white").toInt();
  int redMode = request->arg("red").toInt();
  Schedule.setMode(whiteMode, redMode);
  request->redirect(F("/"));
}

void backToSchedule(AsyncWebServerRequest * request) {
  Schedule.backToSchedule();
  request->redirect(F("/"));
}

// ==================================================================== setup()
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Main.setup()");

  pinMode(LED_BUILTIN, OUTPUT);     // Initialize the LED_BUILTIN pin as an output

  D1Wifi.setup(ssid, password);

  server.on("/get_time", HTTP_GET, getTime);
  server.on("/set_time", HTTP_GET, setTime);
  server.on("/set_time_ntp", HTTP_GET, setTimeFromNTP);
  server.on("/set_light", HTTP_GET, setLight);
  server.on("/back_to_schedule", HTTP_GET, backToSchedule);
  WebServerD1.setup();

  RtcDSClock.setup();
  Schedule.setup();

  Serial.println("Main.loop()");
}
// ==================================================================== loop()
void loop() {
  // put your main code here, to run repeatedly:
  int hour = RtcDSClock.getHour();
  int minute = RtcDSClock.getMinute();
  int day = RtcDSClock.getDay();
  int month = RtcDSClock.getMonth();
  int weekDay = RtcDSClock.getWeekDay();
  Schedule.loop(hour, minute, day, month, weekDay);
}
