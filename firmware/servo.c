#include "servo.h"
#include "config.h"
#include <stdio.h>
#include <unistd.h>

static int caneta_abaixada = -1;

static int escrever_arquivo_pwm(const char *arquivo, long valor) {
    char path[160];
    snprintf(path, sizeof(path), "%s/pwm%d/%s", PWM_CHIP_PATH, PWM_CHANNEL, arquivo);
    FILE *f = fopen(path, "w");
    if (!f) return -1;
    fprintf(f, "%ld\n", valor);
    fclose(f);
    return 0;
}

int servo_init(void) {
    char path[160];
    snprintf(path, sizeof(path), "%s/pwm%d", PWM_CHIP_PATH, PWM_CHANNEL);
    if (access(path, F_OK) != 0) {
        snprintf(path, sizeof(path), "%s/export", PWM_CHIP_PATH);
        FILE *exp = fopen(path, "w");
        if (!exp) return -1;
        fprintf(exp, "%d\n", PWM_CHANNEL);
        fclose(exp);
        usleep(100000);
    }

    escrever_arquivo_pwm("enable", 0);
    escrever_arquivo_pwm("period", PWM_PERIOD_NS);
    escrever_arquivo_pwm("duty_cycle", SERVO_UP_NS);
    escrever_arquivo_pwm("enable", 1);

    caneta_abaixada = 0;
    usleep(300000);
    return 0;
}

void servo_subir(void) {
    if (caneta_abaixada == 0) return;
    escrever_arquivo_pwm("duty_cycle", SERVO_UP_NS);
    caneta_abaixada = 0;
    usleep(300000);
}

void servo_descer(void) {
    if (caneta_abaixada == 1) return;
    escrever_arquivo_pwm("duty_cycle", SERVO_DOWN_NS);
    caneta_abaixada = 1;
    usleep(300000);
}
