#include <DS3231.h>
#include <Wire.h>
#include <WiFiUdp.h>
#include <NTPClient.h>

// clock module class
DS3231 Clock;
RTClib myRTC;

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "sk.pool.ntp.org", 7200, 60000);

bool century = false;
bool h12Flag;
bool pmFlag;

class MyClock {
  public:
    void setup() {
      Serial.println("MyClock setup()");
      
      Wire.begin();
      
      Serial.println("Getting new Date and Time");
      timeClient.begin();
      timeClient.update();

      Serial.print(timeClient.getHours());
      Serial.print(F(":"));
      Serial.print(timeClient.getMinutes());
      Serial.print(F(":"));
      Serial.println(timeClient.getSeconds());

      Clock.setClockMode(false);
      Clock.setHour(timeClient.getHours());
      Clock.setMinute(timeClient.getMinutes());
      Clock.setSecond(timeClient.getSeconds());
    }

    void loop(){
    }

    String getDate(String format){
      return this->format(format);
    }

    String format(String format){
      if(format.indexOf("H") >= 0){
        String hours = String(Clock.getHour(h12Flag, pmFlag), DEC);
        if(hours.length() == 1) hours = "0" + hours;
        format.replace("H", hours);
      }
      
      if(format.indexOf("m") >= 0){
        String minutes = String(Clock.getMinute(), DEC);
        if(minutes.length() == 1) minutes = "0" + minutes;
        format.replace("m", minutes);
      }
      
      if(format.indexOf("s") >= 0){
        String seconds = String(Clock.getSecond(), DEC);
        if(seconds.length() == 1) seconds = "0" + seconds;
        format.replace("s", seconds);
      }

      return format;
    }
};
