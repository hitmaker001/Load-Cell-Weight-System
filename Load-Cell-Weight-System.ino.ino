#include <Wire.h>

#include <HX711.h>

#include <LiquidCrystal_I2C.h>

//#include <Servo.h>

HX711 scale;
LiquidCrystal_I2C lcd(0x27,16,2);
//Servo gate;

#define DT 3
#define SCK 2

int buzzer = 4;
int greenLED = 6;
int redLED = 5; 

float weight;

void setup() {
 
 pinMode(buzzer,OUTPUT);
 pinMode(greenLED,OUTPUT);
 pinMode(redLED,OUTPUT);

// gate.attach(9);
// gate.write(0);

 scale.begin(DT,SCK);
 lcd.init();
 lcd.backlight();

}

void loop() {
 weight = scale.get_units(20);

 if(weight<=0){
  //weight=0;
  lcd.setCursor(0,0);
  lcd.print("MASS: ");
  lcd.print(weight,2);
  lcd.print("kg");

 }
if(weight<50){

  digitalWrite(greenLED,HIGH);
  digitalWrite(redLED,LOW);
  digitalWrite(buzzer,LOW);

  lcd.setCursor(0,1);
  lcd.print("ACCESS OK ");
}
else{
  digitalWrite(greenLED,LOW);
  digitalWrite(redLED,HIGH);
  digitalWrite(buzzer,HIGH);

    lcd.setCursor(0,1);
  lcd.print("OVERLOAD");
}
delay(3000);
}
