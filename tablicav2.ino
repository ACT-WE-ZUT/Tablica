#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Servo.h>
#include <Wire.h>
#include "WE_1.c"  
#include "logo5.c"
#include "Act4.c"

// Definicja pinów dla ILI9341
Adafruit_ILI9341 tft = Adafruit_ILI9341(17, 20, 19 ,18 , 1, 16);

//porty raspberry
#define start 0

#define sw1 12
#define sw2 13
#define sw3 14
#define sw4 15

//Uart1 komuniakcja z slave
#define sTX 4 
#define sRX 5

#define startzapadnia 2
#define zapadnia 3
#define startczujka 6
#define dmuchawaczujka 7 
#define zapadniaczujka 8
#define windagora 9
#define windaczujka 10
#define mosfet 11

/* sUart
1 - nic wylaczony
2 - windagora 
3 - windadol
4 - karuzelaruch
5 - dmuchawa
6 - katapulta
7 - odczyt komenda wykonana
*/

unsigned long timer = 0;
unsigned long timer2 = 0;
unsigned long najlepszyczas = 1000000;
unsigned long poprzedniczas = 0;
unsigned long timer3 = 0;
unsigned long timer4 = 0;
uint8_t stan = 0;
bool odp,startwyzwanie,startprzycisk;
long loswyzwanie;

String wyzwanienazwa = "";

Servo klapaStart;
Servo Zapadnia; 


void krok(){
startwyzwanie = true;
}

void wystartowanie (){
  static unsigned long lastTime; // funkcja niwelująca skutek drgań przycisku zlicza pierwszy impuls po czym przez 100ms jest nieczuła na sygnał
  unsigned long timeNow = millis();
  if (timeNow - lastTime > 50)
  {
  startprzycisk = true;
  lastTime=timeNow;
  return;
  }

}


void wyzwanie(int x, bool a, bool b, bool c, bool d, bool &odp, String &wyzwanienazwa) {
    switch (x) {
        case 1:
            wyzwanienazwa = "Przelacznik A AND \n Przelacznik B";
            odp = a && b;
            break;
        case 2:
            wyzwanienazwa = "Przelacznik A OR \n Przelacznik B";
            odp = a || b;
            break;
        case 3:
            wyzwanienazwa = "Przelacznik A AND \n Przelacznik C";
            odp = a && c;
            break;
        case 4:
            wyzwanienazwa = "Przelacznik A OR \n Przelacznik C";
            odp = a || c;
            break;
        case 5:
            wyzwanienazwa = "Przelacznik A AND \n Przelacznik D";
            odp = a && d;
            break;
        case 6:
            wyzwanienazwa = "Przelacznik A OR \n Przelacznik D";
            odp = a || d;
            break;
        case 7:
            wyzwanienazwa = "Przelacznik B AND \n Przelacznik C";
            odp = b && c;
            break;
        case 8:
            wyzwanienazwa = "Przelacznik B OR \n Przelacznik C";
            odp = b || c;
            break;
        case 9:
            wyzwanienazwa = "Przelacznik B AND \n Przelacznik D";
            odp = b && d;
            break;
        case 10:
            wyzwanienazwa = "Przelacznik B OR \n Przelacznik D";
            odp = b || d;
            break;
        case 11:
            wyzwanienazwa = "Przelacznik C AND \n Przelacznik D";
            odp = c && d;
            break;
        case 12:
            wyzwanienazwa = "Przelacznik C OR \n Przelacznik D";
            odp = c || d;
            break;
        case 13:
            wyzwanienazwa = "Przelacznik A XOR \n Przelacznik D";
            odp = a ^ d;
            break;
        case 14:
            wyzwanienazwa = "Przelacznik A XOR \n Przelacznik B";
            odp = a ^ b;
            break;
        case 15:
            wyzwanienazwa = "Przelacznik A XOR \n Przelacznik C";
            odp = a ^ c;
            break;
        case 16:
            wyzwanienazwa = "Przelacznik B XOR \n Przelacznik C";
            odp = b ^ c;
            break;
        case 17:
            wyzwanienazwa = "Przelacznik B XOR \n Przelacznik D";
            odp = b ^ d;
            break;
        case 18:
            wyzwanienazwa = "Przelacznik C XOR \n Przelacznik D";
            odp = c ^ d;
            break;
      
    }
}


void setup() {

  Serial1.setTX(sTX);
  Serial1.setRX(sRX);

  Serial1.begin(115200);

  randomSeed(analogRead(26));


  pinMode(start, INPUT_PULLUP);
  pinMode(startczujka, INPUT_PULLUP);
  pinMode(dmuchawaczujka, INPUT_PULLUP);
  pinMode(zapadniaczujka, INPUT_PULLUP);
  pinMode(windaczujka, INPUT_PULLUP);
  pinMode(windagora, INPUT_PULLUP);
  pinMode(mosfet,OUTPUT);

  klapaStart.attach(startzapadnia);
  klapaStart.write(0);
  
  Zapadnia.attach(zapadnia);
  Zapadnia.write(0);
  
  attachInterrupt(digitalPinToInterrupt(start), wystartowanie, FALLING);
  attachInterrupt(digitalPinToInterrupt(startczujka), krok, FALLING);
  attachInterrupt(digitalPinToInterrupt(dmuchawaczujka), krok, FALLING);
  attachInterrupt(digitalPinToInterrupt(zapadniaczujka), krok, FALLING);
  attachInterrupt(digitalPinToInterrupt(windaczujka), krok, FALLING);
  attachInterrupt(digitalPinToInterrupt(windagora), krok, FALLING);

    // Inicjalizacja ekranu
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(ILI9341_BLACK);

  Serial1.write(1);
  digitalWrite(mosfet,LOW);
  delay(1000);

}

void loop(){

switch(stan){

  case 0:
  odp=false;
  startwyzwanie=false;
  Serial1.write(1);
  delay(3000);
  digitalWrite(mosfet,HIGH);
  
  stan = 1;
  break;

  case 1:
  poprzedniczas = timer2;
    timer = 0;
    timer2 = 0;
    if(startprzycisk==false)
    {
    tft.startWrite();
    tft.setAddrWindow(0, 0, 320, 240);
    
    for (uint8_t y = 0; y < 240; y++) {
        for (uint16_t x = 0; x < 320; x++) {
            tft.pushColor(pgm_read_word(&logo5[y * 320 + x]));
        }
    }
    tft.endWrite();
    if (startprzycisk==false){delay(4000);}
    else{ stan=2; break;}
    
    tft.startWrite();
    tft.setAddrWindow(0, 0, 320,240 );
    
    for (uint8_t y = 0; y < 240; y++) {
        for (uint16_t x = 0; x < 320; x++) {
            tft.pushColor(pgm_read_word(&WE_1[y * 320 + x]));
        }
    }
tft.endWrite();
 if (startprzycisk==false){delay(4000);}
 else{stan = 2; break;}
    tft.startWrite();
    tft.setAddrWindow(0, 0, 320,240 );
    
    for (uint8_t y = 0; y < 240; y++) {
        for (uint16_t x = 0; x < 320; x++) {
            tft.pushColor(pgm_read_word(&Act4[y * 320 + x]));
        }
    }
tft.endWrite();
 if (startprzycisk==false){delay(4000);}
  }
  else{stan = 2; break;}


  case 2:
  startprzycisk = false;
  timer3 = millis();
  if(timer3-timer4>3000)
  {
  tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Witamy w grze Logiczna pulapka \n Twoim celem jest w jak najkrotszym czasie \n dotarcie pileczka na linie startu \n przechodzac przez 4 logiczne wyzwania\n Powodzenia");
      tft.setCursor(0, 150);
      tft.print("Jezeli jestes gotowy \n ustaw przelaczniki na dolnej pozycji i nacisnij START");
      timer4=millis();
  } 
    if(startprzycisk==true && digitalRead(sw1) == false && digitalRead(sw2) == false && digitalRead(sw3) == false && digitalRead(sw4) == false){stan=3; break;}


  case 3:
    startprzycisk=false;
    klapaStart.write(90);
    timer = millis(); 
    odp=false;
    if(startwyzwanie){
      loswyzwanie = random(1,19);
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Wykonaj wyzwanie nr 1");
      tft.setCursor(0, 120);
      tft.print(wyzwanienazwa);  
      do{
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      if(odp){
        stan = 4;
        startwyzwanie=false;
        }
      }while(!odp); // wraca do sprawdzenia dla tej samej wylosowanej liczby czy odp jest prawda inaczej powrot do funkcji wyzwanie
      break;
      }


    case 4:
      Serial1.write(4);
      klapaStart.write(0);
      odp=false;
      if(startwyzwanie){
      loswyzwanie = random(1,19); // nie powinno usuwac wylosowanego pytania z dostępnej puli pytan zeby sie nie powtarzaly?
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Wykonaj wyzwanie nr 2");
      tft.setCursor(0, 120);
      tft.print(wyzwanienazwa);  
      do{
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      if(odp){
        stan = 5;
        startwyzwanie=false;
      Serial1.write(1);
      break;
        }
        }while(!odp); // wraca do sprawdzenia dla tej samej wylosowanej liczby czy odp jest prawda inaczej powrot do funkcji wyzwanie
      }
    

    case 5:
    Serial1.write(5);
    odp=false;
     if(startwyzwanie){
      loswyzwanie = random(1,19);
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Wykonaj wyzwanie nr 3");
      tft.setCursor(0, 120);
      tft.print(wyzwanienazwa);  
      do{
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      if(odp){
        stan = 6;
        startwyzwanie=false;
        Serial1.write(1);
        break;
        }
        }while(!odp); // wraca do sprawdzenia dla tej samej wylosowanej liczby czy odp jest prawda inaczej powrot do funkcji wyzwanie
      }
  

    case 6:
    Zapadnia.write(90);
    odp=false;
     if(startwyzwanie){
      loswyzwanie = random(1,19);
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Wykonaj wyzwanie nr 4");
      tft.setCursor(0, 120);
      tft.print(wyzwanienazwa);  
      do{
      wyzwanie(loswyzwanie,digitalRead(sw1),digitalRead(sw2),digitalRead(sw3),digitalRead(sw4),odp,wyzwanienazwa);
      if(odp){
        stan = 7;
        startwyzwanie=false;
        Zapadnia.write(0);
        break;
        }
        }while(!odp); // wraca do sprawdzenia dla tej samej wylosowanej liczby czy odp jest prawda inaczej powrot do funkcji wyzwanie
      }


    case 7:
    Serial1.write(2);
    if(startwyzwanie){
    Serial1.write(6);
    delay(100);
    Serial1.write(1);
    delay(100);
    Serial1.write(3);
    startwyzwanie = false;
    stan=8;
    break;
    }
    
  
    case 8:
    timer2 = millis() - timer;
    if(timer2<najlepszyczas){najlepszyczas=timer2;}
    tft.fillScreen(ILI9341_BLACK);  
      tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  
      tft.setTextSize(2);  
      tft.setCursor(0, 0);  
      tft.print("Gratulacje, ukonczyles gre \n twoj czas to:");
      tft.setCursor(0, 120);
      tft.print(timer2/1000);
      tft.setCursor(0, 150);
      tft.print("Poprzedni czas to:\n");
      tft.print(poprzedniczas/1000);
      tft.setCursor(0, 200);
      tft.print("Najlepszy czas to:\n");
      tft.print(najlepszyczas/1000);
      
    //delay(1000);
    Serial1.write(1);
    delay(10000);
    startwyzwanie = false;
    startprzycisk = false;
    timer = timer2 = 0;
    stan = 0;
    break;
  }
}