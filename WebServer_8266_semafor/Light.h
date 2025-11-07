const int OFF = 0;
const int ON = 1;
const int BLINK = 2;

class Light {
  private:
    byte pin;
    int state = OFF; 
    String name;
    int blinkTime = 500;
    
    unsigned long nextChangeTime = 0;
    
  public:
    Light(String name, byte pin) {
      this->name = name;
      this->pin = pin;
      pinMode(pin, OUTPUT);
      on();
    }

    void on(){
      digitalWrite(pin, LOW);
    }
    
    void off(){
      digitalWrite(pin, HIGH);
    }
    
    void blink(){
      unsigned long currentTime = millis();

      if(currentTime >= nextChangeTime) {
        bool status = digitalRead(this->pin);
        digitalWrite(this->pin, !status);
        nextChangeTime = currentTime + blinkTime;
      }
    }
    
    String getName(){
      return this->name;
    }

    void setState(int state){
      if(OFF <= state && state <= BLINK)
        this->state = state;
    }
    
    void loop(){
      switch(state){
        case OFF: 
          off();
          break;
        case ON: 
          on();
          break;
        case BLINK: 
          blink();
          break;
      }
    }
};
