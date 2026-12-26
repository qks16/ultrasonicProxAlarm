/*
The LCD Display circuit:
* LCD RS pin to digital pin 12
* LCD Enable pin to digital pin 11
* LCD D4 pin to digital pin 5
* LCD D5 pin to digital pin 4
* LCD D6 pin to digital pin 3
* LCD D7 pin to digital pin 2
* LCD R/W pin to ground

ultra-sonic sensor circuit (HC-SR04):
* VCC  -> 5V
* Trig -> D9
* Echo -> D10
* GND  -> GND
*/

// include the library code:
#include <LiquidCrystal.h>

//define delay at which the system updates before headers
#define DELAY 1000

//include header files
#include "sensor.h"
#include "alarm.h"

// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const float ALERTDISTANCE = 20;

void setup() {
  // set up HC-SR04 ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  //set up speaker
  pinMode(SPEAKER, OUTPUT);

  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  // Print a message to the LCD.
  lcd.print("hello, world!");
  // Turn on the display:
  lcd.display();
  delay(DELAY * 4);
}

void loop() {
  unsigned long sensorVal = readSensor();

  lcd.setCursor(0, 0);            // top row
  lcd.print("Distance:     ");

  lcd.setCursor(0, 1);            // bottom row

  if (sensorVal == 0) {
    lcd.print("Out of range    ");
    delay(DELAY);                     // easier to read, less flicker
    noTone(SPEAKER)
  } else {
    float distanceCm = sensorVal * 0.0343 / 2.0;;
    lcd.print(distanceCm, 1);
    lcd.print(" cm");    // spaces erase leftover characters
    if (distanceCm < ALERTDISTANCE) {
      lcd.print(" ALERT!!");
      alertSystem();
    } else {
      lcd.print("         ");
      delay(DELAY);    
      noTone(SPEAKER);
    }
  }
}