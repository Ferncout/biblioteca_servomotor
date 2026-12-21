# include <Arduino.h>
# include "soc/gpio_reg.h"

# define SERVO 13
/* Margem de 2250 ms*/
# define LIMITE_INFERIOR 350 // e não 1000
# define LIMITE_SUPERIOR 2600 // e não 2000
// 0000 0000 | 0000 0000 | 0000 0000 | 0000 0000
//                            1 (bit 13 pro registrador 13)

// # define MASCARA (1UL << SERVO)
// Pega o 00000000 00000000 00000000 00000001 e empurra SERVO vezes para a esquerda, ficando
//        00000000 00000000 00010000 00000000

void setup(){
  pinMode(SERVO, OUTPUT);
}

void loop(){
  mover(LIMITE_INFERIOR, LIMITE_SUPERIOR, 20);
  mover(LIMITE_SUPERIOR, LIMITE_INFERIOR, 20);
}




struct SERVO_MOTOR {
  uint16_t posicao;
  uint8_t angulo;
  uint8_t velocidade;
};

void pulso (uint16_t us){
  REG_SET_BIT(GPIO_OUT_REG, 1UL << SERVO);
  delayMicroseconds(us);
  REG_CLR_BIT(GPIO_OUT_REG, 1UL << SERVO);
  delay(18);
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
}