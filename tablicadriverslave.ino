#include <Stepper.h>


#define ILOSC_KROKOW 32
#define predkosc 100 //max 255 min 0

#define dmuchawa 6
#define katapulta 7
#define windagora 8
#define windadol 9
#define windapwm 10
#define karuzelaczujka 11

Stepper mojSilnik(ILOSC_KROKOW, 0, 2, 1, 3);

void setup() {

  Serial1.setTX(4);
  Serial1.setRX(5);

  Serial1.begin(115200);

  pinMode(dmuchawa,OUTPUT);
  pinMode(katapulta,OUTPUT);

  pinMode(windagora,OUTPUT);
  pinMode(windadol,OUTPUT);  
  pinMode(windapwm,OUTPUT);

  pinMode(karuzelaczujka,INPUT_PULLUP);

  mojSilnik.setSpeed(500);
}

void stopAll(){
  digitalWrite(dmuchawa,LOW);
  digitalWrite(katapulta,LOW);
  digitalWrite(windagora,LOW);
  digitalWrite(windadol,LOW);
}

void loop() {

  if (Serial1.available()) {

    uint8_t cmd = Serial1.read();

    switch(cmd){

      case 1:
      while(digitalRead(karuzelaczujka) == HIGH)
      {
        mojSilnik.step(1);
      }
        stopAll();
        delay(100);
        Serial1.write(7);
        break;

      case 2:
        stopAll();
        delay(100);
        digitalWrite(windagora,HIGH);
        analogWrite(windapwm,predkosc);
        Serial1.write(7);
        break;

      case 3:
        stopAll();
        delay(100);
        digitalWrite(windadol,HIGH);
        analogWrite(windapwm,predkosc);
        Serial1.write(7);
        break;

      case 4:
        stopAll();
        delay(100);
        mojSilnik.step(2048);
        Serial1.write(7);
        break;

      case 5:
        stopAll();
        delay(100);
        digitalWrite(dmuchawa,HIGH);
        Serial1.write(7);
        break;

      case 6:
        stopAll();
        delay(100);
        digitalWrite(katapulta,HIGH);
        Serial1.write(7);
        break;

      default:
        break;
    }
  }
}