# include "SERVO.h"

void setup(){
  pinMode(SERVO, OUTPUT);
  Serial.begin(115200);
}

void loop(){
  SERVO_modoCalibracao(300, 2800);
}