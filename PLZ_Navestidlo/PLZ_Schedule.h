//Jun: sobota/nedela:
//9:30, 10:00, 11:00, 11:30, 12:00, 12:30, 13:00, 14:00, 14:30, 15:00, 15:30, 16:30
//Jul/august: piatok/sobota/nedela:
//9:30, 10:00, 11:00, 11:30, 12:00, 12:30, 13:00, 14:00, 14:30, 15:00, 15:30, 16:30, 17:30, 18:30*
//September: sobota/nedela a 1. a 15.9. :
//9:30, 10:00, 11:00, 11:30, 12:00, 12:30, 13:00, 14:00, 14:30, 15:00, 15:30, 16:30
const int PIATOK = 5;
const int SOBOTA = 6;
const int NEDELA = 0;
const int CUSTOM_DAY = 8;

const int JUN = 6;
const int JUL = 7;
const int AUGUST = 8;
const int SEPTEMBER = 9;

const int SCHEDULE_SHORT = 1;
const int SCHEDULE_LONG = 2;

int scheduleDays[12][4] = {
  // den v tyzdni, mesiac, den v mesiaci
  {SOBOTA, JUN, 0, SCHEDULE_SHORT},  // jun - sobota
  {NEDELA, JUN, 0, SCHEDULE_SHORT},  // jun - nedela
  
  {PIATOK, JUL, 0, SCHEDULE_LONG},  // jul - piatok
  {SOBOTA, JUL, 0, SCHEDULE_LONG},  // jul - sobota
  {NEDELA, JUL, 0, SCHEDULE_LONG},  // jul - nedela
  
  {PIATOK, AUGUST, 0, SCHEDULE_LONG},  // august - piatok
  {SOBOTA, AUGUST, 0, SCHEDULE_LONG},  // august - sobota
  {NEDELA, AUGUST, 0, SCHEDULE_LONG},  // august - nedela
  
  {SOBOTA, SEPTEMBER, 0, SCHEDULE_SHORT},  // september - sobota
  {NEDELA, SEPTEMBER, 0, SCHEDULE_SHORT},  // september - nedela
  
  {CUSTOM_DAY, SEPTEMBER, 1, SCHEDULE_SHORT},  // september - 1.9.
  {CUSTOM_DAY, SEPTEMBER, 15, SCHEDULE_SHORT}, // september - 15.9.
};

int scheduleShort[13][2] = {
  {9, 30},
  {10, 0},
  {10, 30},
  {11, 0},
  {11, 30},
  {12, 0},
  {12, 30},
  {13, 0},
  {14, 0},
  {14, 30},
  {15, 0},
  {15, 30},
  {16, 30},
};

int scheduleLong[15][2] = {
  {9, 30},
  {10, 0},
  {10, 30},
  {11, 0},
  {11, 30},
  {12, 0},
  {12, 30},
  {13, 0},
  {14, 0},
  {14, 30},
  {15, 0},
  {15, 30},
  {16, 30},
  {17, 30},
  {18, 30},
};
