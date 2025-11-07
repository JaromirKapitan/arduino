#include "RTClib.h"
#include <WiFiUdp.h>
#include <NTPClient.h>

class RtcDS3231 {
  private:
    RTC_DS3231 rtc;
    WiFiUDP ntpUDP;
    bool running = false;

  public:
    void setup() {
      Serial.println("RtcDS3231.setup()");

      if (rtc.begin()) {
        running = true;
      }

      setTimeFromNTP();
    }

    void setTimeFromNTP() {
      NTPClient timeClient(ntpUDP, "sk.pool.ntp.org", 7200, 60000);
      timeClient.begin();
      int attempts = 3;
      while (!timeClient.update() && attempts > 0) {
        Serial.println("RtcDS3231: timeClient.update() ");
        timeClient.forceUpdate();
        attempts--;
      }
      Serial.print("RtcDS3231: epochTime: ");
      Serial.println(timeClient.getEpochTime());

      if (attempts > 0) {
        Serial.println("RtcDS3231: epochTime SUUCESS ");
        rtc.adjust(timeClient.getEpochTime());
      } else {
        Serial.println("RtcDS3231: epochTime ERROR ");
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      }

      //      NTPClient timeClient(ntpUDP, "sk.pool.ntp.org", 7200, 60000);
      //      timeClient.begin();
      //      timeClient.update();
      //
      //      time_t epochTime = timeClient.getEpochTime();
      //      Serial.print("epochTime: ");
      //      Serial.println(epochTime);
      //      rtc.adjust(epochTime);
    }

    void setTime(int epochTime) {
      Serial.print("RtcDS3231: Mine epochTime: ");
      Serial.println(epochTime);
      rtc.adjust(epochTime);
    }

    String getDate(String format) {
      if (!running) {
        return "RTC not runnning";
      }

      return this->format(format);
    }

    String format(String format) {
      DateTime now = rtc.now();

      if (format.indexOf("dow") >= 0) {
        String dow = String(now.dayOfTheWeek(), DEC);
        format.replace("dow", dow);
      }

      if (format.indexOf("d") >= 0) {
        String day = String(now.day(), DEC);
        if (day.length() == 1) day = "0" + day;
        format.replace("d", day);
      }

      if (format.indexOf("m") >= 0) {
        String month = String(now.month(), DEC);
        if (month.length() == 1) month = "0" + month;
        format.replace("m", month);
      }

      if (format.indexOf("y") >= 0) {
        String year = String(now.year(), DEC);
        format.replace("y", year);
      }


      if (format.indexOf("H") >= 0) {
        String hours = String(now.hour(), DEC);
        if (hours.length() == 1) hours = "0" + hours;
        format.replace("H", hours);
      }

      if (format.indexOf("i") >= 0) {
        String minutes = String(now.minute(), DEC);
        if (minutes.length() == 1) minutes = "0" + minutes;
        format.replace("i", minutes);
      }

      if (format.indexOf("s") >= 0) {
        String seconds = String(now.second(), DEC);
        if (seconds.length() == 1) seconds = "0" + seconds;
        format.replace("s", seconds);
      }

      return format;
    }

    int getWeekDay() {
      DateTime now = rtc.now();
      return now.dayOfTheWeek();
    }

    int getHour() {
      DateTime now = rtc.now();
      return now.hour();
    }

    int getMinute() {
      DateTime now = rtc.now();
      return now.minute();
    }

    int getSecond() {
      DateTime now = rtc.now();
      return now.second();
    }

    int getDay() {
      DateTime now = rtc.now();
      return now.day();
    }

    int getMonth() {
      DateTime now = rtc.now();
      return now.month();
    }

    int getYear() {
      DateTime now = rtc.now();
      return now.year();
    }
};
