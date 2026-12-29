# include "SERVO.h"

void SERVO_iniciar(){
  pinMode(SERVO, OUTPUT);
}

void SERVO_pulso (uint16_t us){
  Serial.println(us);
  REG_WRITE(GPIO_OUT_W1TS_REG, 1UL << SERVO);
  delayMicroseconds(us);
  REG_WRITE(GPIO_OUT_W1TC_REG, 1UL << SERVO);
  delay(100);
}

void SERVO_mover (uint16_t inicio, uint16_t fim, uint16_t passo){
  if (inicio < fim){
    for (uint16_t us = inicio; us < fim; us += passo){
      SERVO_pulso(us);
    }
  }
  else{
    for (uint16_t us = inicio; us > fim; us -= passo){
      SERVO_pulso(us);
    }
  }
  SERVO_pulso(fim);
}

void SERVO_modoCalibracao(uint16_t LIMITE_INFERIOR_ABS, uint16_t LIMITE_SUPERIOR_ABS){
  static int us = 1500;

  if (Serial.available() > 0){
      String input = Serial.readStringUntil('\n');
      input.trim();

      us = input.toInt();

      if (us >= LIMITE_INFERIOR_ABS && us <= LIMITE_SUPERIOR_ABS) { // Se estiver na faixa absoluta
          Serial.print("Indo para ");
          Serial.println(us);
      }
      else {
          Serial.print("Valor fora da faixa");
      }
  }

  SERVO_pulso(us);

}