# biblioteca_servomotor

Controle de um servomotor **SG90** com **ESP32**, escrito do zero, **sem usar bibliotecas de servo** (nada de `Servo.h` ou `ESP32Servo`).

O objetivo do projeto é aprender como um servo funciona por dentro: gerar o sinal PWM "na mão", mexer direto nos registradores de GPIO do ESP32 e, aos poucos, transformar isso numa biblioteca própria.

## Hardware

| Item | Detalhe |
|---|---|
| Placa | ESP32 DOIT DevKit V1 |
| Servo | SG90 (180°, analógico) |
| Alimentação do servo | 5 V (fonte externa de preferência) |

### Ligação

| Fio do SG90 | Liga em |
|---|---|
| Marrom (GND) | GND do ESP32 **e** GND da fonte |
| Vermelho (V+) | 5 V (pino VIN/5V da placa ou fonte externa) |
| Laranja (sinal) | GPIO 13 |

> ⚠️ **Não alimente o servo pelo pino 3V3.** Nos picos de corrente o regulador não aguenta e o ESP32 reinicia sozinho. Com fonte externa, os **GNDs precisam estar ligados juntos**. Um capacitor de 100 a 470 µF entre V+ e GND do servo ajuda a segurar os picos.

## Como o sinal funciona

O SG90 espera um pulso a cada **20 ms** (50 Hz). A **largura** desse pulso diz o ângulo:

```
        ┌──┐                    ┌──┐
        │  │                    │  │
────────┘  └────────────────────┘  └──────
        ←──→ largura do pulso (≈0,5 a 2,4 ms) = ângulo
        ←──────── período = 20 ms ─────────→
```

Os valores exatos variam de servo para servo, por isso é preciso **calibrar** (ver [#3](https://github.com/Ferncout/biblioteca_servomotor/issues/3)).

## Como o código funciona hoje

Tudo está em [`src/main.cpp`](src/main.cpp):

- **`pulso(us)`**: gera um pulso por *bit-banging*. Liga o GPIO escrevendo direto no registrador de saída (`REG_SET_BIT(GPIO_OUT_REG, 1UL << SERVO)`), espera `us` microssegundos, desliga (`REG_CLR_BIT`) e espera o resto do período.
- **`mover(inicio, fim, passo)`**: leva o servo de `inicio` até `fim` (em µs), andando `passo` µs a cada pulso. Como sai um pulso a cada ~20 ms, o `passo` controla a velocidade.
- **`loop()`**: faz o servo ir e voltar entre `LIMITE_INFERIOR` e `LIMITE_SUPERIOR`.

## Como compilar e gravar

O projeto usa [PlatformIO](https://platformio.org/) (extensão do VS Code).

1. Abra a pasta do projeto no VS Code com o PlatformIO instalado.
2. Conecte o ESP32 pelo USB.
3. Clique em **Upload** (→) na barra inferior, ou rode:

```bash
pio run --target upload
```

## Estrutura

```
├── src/main.cpp      código atual (servo + exemplo)
├── lib/              onde a biblioteca vai morar (ver #6)
├── include/          headers do projeto
├── test/             testes
└── platformio.ini    configuração da placa
```

## Próximos passos

As melhorias planejadas estão nas [issues](https://github.com/Ferncout/biblioteca_servomotor/issues). Uma ordem sugerida:

**Arrumar o que já existe**
- [ ] [#1](https://github.com/Ferncout/biblioteca_servomotor/issues/1) `mover()` não termina exatamente no destino
- [ ] [#2](https://github.com/Ferncout/biblioteca_servomotor/issues/2) Corrigir comentários
- [ ] [#3](https://github.com/Ferncout/biblioteca_servomotor/issues/3) Rotina de calibração pelo Monitor Serial
- [ ] [#4](https://github.com/Ferncout/biblioteca_servomotor/issues/4) Mover por ângulo (graus → µs) com limites

**Virar uma biblioteca**
- [ ] [#5](https://github.com/Ferncout/biblioteca_servomotor/issues/5) Usar a struct `SERVO_MOTOR`
- [ ] [#6](https://github.com/Ferncout/biblioteca_servomotor/issues/6) Separar em `lib/` + exemplo
- [ ] [#7](https://github.com/Ferncout/biblioteca_servomotor/issues/7) Usar W1TS/W1TC
- [ ] [#8](https://github.com/Ferncout/biblioteca_servomotor/issues/8) Tratar os GPIO 32 a 39

**Movimento melhor**
- [ ] [#9](https://github.com/Ferncout/biblioteca_servomotor/issues/9) Movimento não bloqueante
- [ ] [#10](https://github.com/Ferncout/biblioteca_servomotor/issues/10) Velocidade em °/s e aceleração suave

**Hardware do ESP32**
- [ ] [#11](https://github.com/Ferncout/biblioteca_servomotor/issues/11) PWM por hardware (LEDC)
- [ ] [#12](https://github.com/Ferncout/biblioteca_servomotor/issues/12) Vários servos com interrupção de timer

## Referências

- [ESP32 Technical Reference Manual](https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf), capítulo *IO MUX and GPIO Matrix* (registradores `GPIO_OUT_REG`, `GPIO_OUT_W1TS_REG`, `GPIO_OUT_W1TC_REG`) e capítulo do *LED PWM Controller* (LEDC)
- Datasheet do SG90 (varia entre fabricantes; use como ponto de partida e calibre o seu)
