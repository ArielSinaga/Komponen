#include <Arduino.h>
#include <Stepper.h>

const int dir = 8;
const int step = 9;

const int SPR = 200;

void setup() {
  pinMode(dir, OUTPUT);
  pinMode(step, OUTPUT);
}

void loop() {
  digitalWrite(dir, HIGH); 

  while(1) {
    digitalWrite(step, HIGH); 
    delayMicroseconds(500);      
    digitalWrite(step, LOW);  
    delayMicroseconds(500);
  }
}
