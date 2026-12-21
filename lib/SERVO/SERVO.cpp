# include "SERVO.h"

void pulso (uint16_t us){
  Serial.println(us);
  REG_SET_BIT(GPIO_OUT_REG, 1UL << SERVO);
  delayMicroseconds(us);
  REG_CLR_BIT(GPIO_OUT_REG, 1UL << SERVO);
  delay(100);
}

void mover (uint16_t inicio, uint16_t fim, uint16_t passo){
  if (inicio < fim){
    for (uint16_t us = inicio; us < fim; us += passo){
      pulso(us);
    }
  }
  else{
    for (uint16_t us = inicio; us > fim; us -= passo){
      pulso(us);
    }
  }
  pulso(fim);
}