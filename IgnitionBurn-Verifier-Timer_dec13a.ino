#include <Wire.h>  
#include "LiquidCrystal_I2C.h"
LiquidCrystal_I2C lcd(0x27, 16, 2); 
//REMEMBER DATA TYPES
const int Digital_flamesensorpin=10;
const int Analog_flamesensorpin=A0;
const int LEDpin=13;
const int Buzzerpin=5;
unsigned long Burnstart_ms=0;
unsigned long Burnduration_ms=0;
const int D_Activeflame=LOW;
int peakreading=0;
const int threshold=650;
bool isburning=false;

void setup() {
  Serial.begin(9600);
  //pinMode is very important - dont forget 
  pinMode(Digital_flamesensorpin, INPUT);// analog pins dont require mode declaration
  pinMode(LEDpin,OUTPUT);
  pinMode(LED_BUILTIN,OUTPUT);
  pinMode(Buzzerpin,OUTPUT);

lcd.begin();
lcd.backlight();
lcd.print("SYSTEM ONLINE !!");
delay(1000);
lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("STATE: STANDBY");
}

void loop() {
  unsigned long now = millis(); //this is here so that even though the circuit has been powered on earlier the fresh restart has a new start time for each iteration
int reading = analogRead(Analog_flamesensorpin);
int D_State = digitalRead(Digital_flamesensorpin);
bool DigitalFlameOn=(D_State==D_Activeflame); //ternary operator functioning variable verifier
digitalWrite(LED_BUILTIN, DigitalFlameOn? HIGH:LOW); //ternary operator --> if+else can also be used

Serial.print("A0: ");
Serial.print(reading);
Serial.print(" | D0: ");
Serial.println(D_State);

if(!isburning && (reading<=threshold && DigitalFlameOn)){
  isburning=true;
lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("FIRE PROXIMITY!!");
  lcd.setCursor(0,1);
  lcd.print("STATE: IGNITION ");
  Burnstart_ms=now;
  peakreading=reading;
  digitalWrite(LEDpin,HIGH);
  tone(Buzzerpin,500);
}
else if(isburning && reading<=threshold){
  if(reading<peakreading){
    peakreading=reading;
  }
}
else if(isburning && reading>threshold){
  isburning=false;
  Burnduration_ms=now-Burnstart_ms;//Burnend_ms=now;is correct but Burnduration_ms=now; is wrong because time after ignition has actually begun and gradually ended is needed
  digitalWrite(LEDpin,LOW);
  noTone(Buzzerpin);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("STATUS: COMPLETE");
 delay(1000);
  lcd.clear();
  lcd.print("BurnTime: ");
  lcd.print(Burnduration_ms);
  lcd.setCursor(0,1);
  lcd.print("PeakRead: ");
  lcd.print(peakreading);
}
}