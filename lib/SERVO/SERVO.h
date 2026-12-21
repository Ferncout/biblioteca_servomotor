# pragma once

# include <config.h>

Preferences prefs;

prefs.begin("SERVO", false);

void SERVO_pulso (uint16_t us);

void SERVO_mover (uint16_t inicio, uint16_t fim, uint16_t passo);

void SERVO_modoCalibracao(uint16_t LIMITE_INFERIOR_ABS = 300, uint16_t LIMITE_SUPERIOR_ABS = 2800);