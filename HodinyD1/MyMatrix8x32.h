#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>
#ifndef PSTR
 #define PSTR // Make Arduino Due happy
#endif

#define PIN 2

Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(32, 8, PIN,
  NEO_MATRIX_BOTTOM     + NEO_MATRIX_RIGHT +
  NEO_MATRIX_COLUMNS + NEO_MATRIX_ZIGZAG,
  NEO_GRB            + NEO_KHZ800);

class MyMatrix{
  public:
    void setup() {
      Serial.println("Matrix setup()");

      // setup neopixel matrix
      matrix.begin();
      // nastavenia do metod
      matrix.setTextWrap(false);
      matrix.setTextSize(1);
      matrix.setBrightness(20);
      matrix.setTextColor(matrix.Color(136, 0, 0));
      // FONT
    }

    void show(String text){
      matrix.fillScreen(0);
      matrix.setCursor(1, 0);
      matrix.print(text);
      matrix.show();
    }

    void setColor(String hexstring){
      if(hexstring.length() != 7) return;
      
      long number = (long) strtol( &hexstring[1], NULL, 16);
      int r = number >> 16;
      int g = number >> 8 & 0xFF;
      int b = number & 0xFF;
  
      matrix.setTextColor(matrix.Color(r, g, b));
    }

    void scroll(String text){
      int y = text.length() * -6;

      for(int x = matrix.width(); x > y; x--){
        matrix.fillScreen(0);
        matrix.setCursor(x, 0);
        matrix.print(text);
        matrix.show();
          
        delay(100);
      }

      matrix.setTextColor(matrix.Color(136, 0, 0));
      delay(100);
    }
};
