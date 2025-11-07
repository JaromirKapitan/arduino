#include "PLZ_Schedule.h"

class PlzTimeSchedule {
  private:
    int timeDelay = plzTimeDelay * 60 * 1000; // 1 * 60 * 1000 = 1 minute
    unsigned long nextChangeTime = 0;
    bool plzWhiteStatus = HIGH;
    bool plzRedStatus = LOW;

    const int colHour = 0;
    const int colMinute = 1;

    const int colDayOfWeek = 0;
    const int colMonth = 1;
    const int colDay = 2;
    const int colSchedule = 3;

    // custom rezim -> zapnute specialne navestie
    int plzMode = 0;
    int blinkTime = 500;
    unsigned long nextBlinkTime = 0;
    int plzWhiteMode = lightOff;
    int plzRedMode = lightOff;

    int current_dow;
    int current_day;
    int current_month;

    int *schedule;
    bool isSchedule = false;

  public:
    void setup() {
      Serial.println("PlzTimeSchedule.setup()");

      Serial.println("PlzTimeSchedule: plzWhitePin init");
      pinMode(plzWhitePin, OUTPUT);
      Serial.println("PlzTimeSchedule: plzRedPin init");
      pinMode(plzRedPin, OUTPUT);

      digitalWrite(plzWhitePin, LOW);
      digitalWrite(plzRedPin, LOW);
      delay(3000);
      digitalWrite(plzWhitePin, HIGH);
    }

    void loop(int hour, int minute, int day, int month, int weekDay) {
      // nastav harmonogram podla dna(dna v tyzdni) a mesiaca
      if (current_dow != weekDay || current_day != day || current_month != month) {
        current_dow = weekDay;
        current_day = day;
        current_month = month;

        for (int i = 0; i < sizeof scheduleDays / sizeof scheduleDays[0]; i++) {
          if (scheduleDays[i][colMonth] == month && ( scheduleDays[i][colDay] == day || scheduleDays[i][colDayOfWeek] == weekDay)) {
            if(scheduleDays[i][colSchedule] == SCHEDULE_SHORT)
              schedule *= scheduleShort;
            if(scheduleDays[i][colSchedule] == SCHEDULE_LONG)
              schedule *= scheduleLong;
            isSchedule = true;
            break;
          }
          isSchedule = false;
        }
      }

      // nastav zasviet bielu a zahas cervenu
      unsigned long currentTime = millis();
      for (int i = 0; i < sizeof schedule / sizeof schedule[0]; i++) {
        if (nextChangeTime == 0 && schedule[i][colHour] == hour && schedule[i][colMinute] == minute)
        {
          Serial.println("PlzTimeSchedule: White ON");
          plzWhiteStatus = LOW;
          plzRedStatus = HIGH;
          show();
          nextChangeTime = currentTime + timeDelay;
        }
      }

      // nastav - zahas bielu a zaviet cervenu 
      if (nextChangeTime > 0 && currentTime >= nextChangeTime) {
        Serial.println("White OFF");
        plzWhiteStatus = HIGH;
        plzRedStatus = LOW;
        show();
        nextChangeTime = 0;
      }

      // nastav svetla podla harmonogramu alebo vykonaj pozadovanu operaciu
      if (plzMode == 0)
        show();
      else
        blink();
    }

    void show() {
      digitalWrite(plzWhitePin, plzWhiteStatus);
      digitalWrite(plzRedPin, plzRedStatus);
    }

    void blink() {
      unsigned long currentTime = millis();

      if (currentTime >= nextBlinkTime) {
        if (plzWhiteMode == lightBlink) {
          digitalWrite(plzWhitePin, !digitalRead(plzWhitePin));
        }

        if (plzRedMode == lightBlink) {
          digitalWrite(plzRedPin, !digitalRead(plzRedPin));
        }

        nextBlinkTime = currentTime + blinkTime;
      }
    }

    void setMode(int whiteMode, int redMode) {
      plzMode = 1;
      plzWhiteMode = whiteMode;
      plzRedMode = redMode;

      digitalWrite(plzWhitePin, plzWhiteMode > 0 ? LOW : HIGH);
      digitalWrite(plzRedPin, plzRedMode > 0 ? LOW : HIGH);

      Serial.println("setMode " + String(plzMode) + " white:" + String(plzWhiteMode) + " red:" + String(plzRedMode));
    }

    void backToSchedule() {
      plzMode = 0;
      plzWhiteMode = lightOff;
      plzRedMode = lightOff;
      show();

      Serial.println("PlzTimeSchedule: backToSchedule Mode: " + String(plzMode) + " white:" + String(plzWhiteMode) + " red:" + String(plzRedMode));
    }
};
