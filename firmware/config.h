#ifndef CONFIG_H
#define CONFIG_H

/*
 * Configuracao central do hardware:
 * pinos GPIO, calibracao dos motores, PWM do servo e barramento OLED.
 */

/* --- Motores 28BYJ-48 com driver ULN2003; bancos/pinos do AM335x --- */
/* Eixo X: IN1=P8_11, IN2=P8_12, IN3=P8_14 e IN4=P8_15. */
#define X_IN1_BANK 1
#define X_IN1_PIN  13
#define X_IN2_BANK 1
#define X_IN2_PIN  12
#define X_IN3_BANK 0
#define X_IN3_PIN  26
#define X_IN4_BANK 1
#define X_IN4_PIN  15

/* Eixo Y: IN1=P8_16, IN2=P8_08, IN3=P8_18 e IN4=P8_10. */
#define Y_IN1_BANK 1
#define Y_IN1_PIN  14
#define Y_IN2_BANK 2
#define Y_IN2_PIN  3
#define Y_IN3_BANK 2
#define Y_IN3_PIN  1
#define Y_IN4_BANK 2
#define Y_IN4_PIN  4

/* Calibracao mecanica: quantidade estimada de passos por milimetro em cada eixo. */
#define STEPS_PER_MM_X   100.0f
#define STEPS_PER_MM_Y   100.0f
#define STEP_DELAY_US    2500

/* --- Servo do eixo Z: canal PWM para levantar ou abaixar a caneta --- */
#define PWM_CHIP_PATH    "/sys/class/pwm/pwmchip0"
#define PWM_CHANNEL      0
#define PWM_PERIOD_NS    20000000
#define SERVO_UP_NS      1000000
#define SERVO_DOWN_NS    840000

/* --- Display OLED: dispositivo I2C e endereco de 7 bits --- */
#define OLED_I2C_DEV     "/dev/i2c-2"
#define OLED_I2C_ADDR    0x3C

#endif
