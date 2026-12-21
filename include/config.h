# pragma once

# include <Arduino.h>
# include "soc/gpio_reg.h"
# include <Preferences.h>

# define SERVO 13
// Limites Calibrados
# define LIMITE_INFERIOR 346 // 345 e não 1000
# define LIMITE_SUPERIOR 2619 // e não 2000

// # define LIMITE_INFERIOR_ABS 300 
// # define LIMITE_SUPERIOR_ABS 2800 