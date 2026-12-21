# include "SERVO.h"

void setup(){
  pinMode(SERVO, OUTPUT);
  Serial.begin(115200);
}

void loop(){
  SERVO_mover(1000, 2000, 30);
}