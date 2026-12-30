#include <stdio.h>
#include "gpio.h"
#include "stepper.h"
#include "servo.h"
#include "oled.h"
#include "gcode.h"

/*
 * Ponto de entrada do programa:
 * recebe o arquivo G-code, inicializa os módulos e coordena o encerramento.
 */
int main(int argc, char *argv[]) {
    /* argv[0] e o nome do executavel; argv[1] deve ser o caminho do G-code. */
    if (argc < 2) {
        printf("Uso: %s <arquivo.gcode>\n", argv[0]);
        return 1;
    }

    /* Prepara as interfaces de hardware antes de executar qualquer movimento. */
    gpio_init();
    stepper_init();
    servo_init();
    oled_init();

    /* Informa ao usuario que a execucao vai comecar. */
    oled_escrever("IMPRIMINDO...", "PROGRESSO: 0%");
    printf("Executando %s...\n", argv[1]);

    /* A funcao retorna valor negativo quando nao consegue abrir. */
    if (gcode_executar_arquivo(argv[1]) < 0) {
        printf("Erro ao abrir o arquivo %s\n", argv[1]);
        oled_escrever("ERRO ARQUIVO", "NAO ENCONTRADO");
        servo_subir();
        stepper_desligar();
        return 1;
    }

    servo_subir();
    stepper_desligar();

    oled_escrever("CONCLUIDO!", "100%");
    printf("Execucao concluida (100%%)!\n");
    return 0;
}
