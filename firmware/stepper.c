#include "stepper.h"
#include "config.h"
#include "gpio.h"
#include <stdlib.h>
#include <unistd.h>

static int pinos_x[4];
static int pinos_y[4];
static int fase_x = 0;
static int fase_y = 0;
static long pos_x = 0;
static long pos_y = 0;

/* Sequencia de passo completo com duas bobinas energizadas. */
static const int seq[4][4] = {
    {1, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 1},
    {1, 0, 0, 1}
};

static void aplicar_fase(const int pinos[4], int fase) {
    for (int i = 0; i < 4; i++) {
        gpio_escrever(pinos[i], seq[fase][i]);
    }
}

int stepper_init(void) {
    pinos_x[0] = gpio_configurar_saida(X_IN1_BANK, X_IN1_PIN);
    pinos_x[1] = gpio_configurar_saida(X_IN2_BANK, X_IN2_PIN);
    pinos_x[2] = gpio_configurar_saida(X_IN3_BANK, X_IN3_PIN);
    pinos_x[3] = gpio_configurar_saida(X_IN4_BANK, X_IN4_PIN);

    pinos_y[0] = gpio_configurar_saida(Y_IN1_BANK, Y_IN1_PIN);
    pinos_y[1] = gpio_configurar_saida(Y_IN2_BANK, Y_IN2_PIN);
    pinos_y[2] = gpio_configurar_saida(Y_IN3_BANK, Y_IN3_PIN);
    pinos_y[3] = gpio_configurar_saida(Y_IN4_BANK, Y_IN4_PIN);

    stepper_desligar();
    return 0;
}

static void passo_x(int dir) {
    fase_x = (fase_x + (dir > 0 ? 1 : 3)) % 4;
    aplicar_fase(pinos_x, fase_x);
    pos_x += dir;
}

static void passo_y(int dir) {
    fase_y = (fase_y + (dir > 0 ? 1 : 3)) % 4;
    aplicar_fase(pinos_y, fase_y);
    pos_y += dir;
}

/*
 * Move os dois eixos ate as coordenadas-alvo em passos.
 * O erro acumulado coordena os passos de X e Y para aproximar uma linha reta.
 */
void stepper_mover_para(long alvo_x, long alvo_y, int delay_us) {
    if (delay_us < 1500) delay_us = 1500;

    long dx = labs(alvo_x - pos_x);
    long dy = labs(alvo_y - pos_y);
    int sx = (pos_x < alvo_x) ? 1 : -1;
    int sy = (pos_y < alvo_y) ? 1 : -1;
    long err = dx - dy;

    while (pos_x != alvo_x || pos_y != alvo_y) {
        long e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            passo_x(sx);
        }
        if (e2 < dx) {
            err += dx;
            passo_y(sy);
        }
        usleep((useconds_t)delay_us);
    }
}

void stepper_zerar_origem(void) {
    pos_x = 0;
    pos_y = 0;
}

void stepper_desligar(void) {
    for (int i = 0; i < 4; i++) {
        gpio_escrever(pinos_x[i], 0);
        gpio_escrever(pinos_y[i], 0);
    }
}
