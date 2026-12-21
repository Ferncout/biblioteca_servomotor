# include "SERVO.h"

void setup(){
  SERVO_iniciar();
  Serial.begin(115200);
}

void loop(){
  SERVO_modoCalibracao(300, 2800);
}