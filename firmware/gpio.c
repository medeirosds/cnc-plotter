#include "gpio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

/* Numero base de GPIO para cada um dos quatro bancos do AM335x. */
static int bank_base[4] = {-1, -1, -1, -1};

/*
 * Examina os controladores gpiochip do sysfs e associa cada banco AM335x
 * ao seu numero base global. Usa valores convencionais como fallback.
 */
int gpio_init(void) {
    DIR *d = opendir("/sys/class/gpio");
    if (!d) return -1;

    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strncmp(ent->d_name, "gpiochip", 8) != 0) continue;

        char path[256], link[256], base_str[32];
        snprintf(path, sizeof(path), "/sys/class/gpio/%s/base", ent->d_name);
        FILE *f = fopen(path, "r");
        if (!f) continue;
        if (!fgets(base_str, sizeof(base_str), f)) {
            fclose(f);
            continue;
        }
        fclose(f);
        int base = atoi(base_str);

        snprintf(path, sizeof(path), "/sys/class/gpio/%s/device", ent->d_name);
        ssize_t len = readlink(path, link, sizeof(link) - 1);
        if (len > 0) {
            link[len] = '\0';
            if (strstr(link, "44e07000")) bank_base[0] = base;
            else if (strstr(link, "4804c000")) bank_base[1] = base;
            else if (strstr(link, "481ac000")) bank_base[2] = base;
            else if (strstr(link, "481ae000")) bank_base[3] = base;
        }
    }
    closedir(d);

    for (int i = 0; i < 4; i++) {
        if (bank_base[i] < 0) bank_base[i] = i * 32;
    }
    return 0;
}

/*
 * Converte banco/pino para numero GPIO global, exporta-o se necessario
 * e configura-o como saida. Retorna o numero global ou -1 em caso de erro.
 */
int gpio_configurar_saida(int bank, int pin) {
    if (bank < 0 || bank > 3 || pin < 0 || pin > 31) return -1;
    int gpio_num = bank_base[bank] + pin;

    char path[128];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d", gpio_num);
    if (access(path, F_OK) != 0) {
        FILE *exp = fopen("/sys/class/gpio/export", "w");
        if (!exp) return -1;
        fprintf(exp, "%d\n", gpio_num);
        fclose(exp);
        usleep(50000);
    }

    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/direction", gpio_num);
    FILE *dir = fopen(path, "w");
    if (!dir) return -1;
    fprintf(dir, "out\n");
    fclose(dir);

    gpio_escrever(gpio_num, 0);
    return gpio_num;
}

/* Escreve nivel logico 0 ou 1 no arquivo value do pino exportado. */
void gpio_escrever(int gpio_num, int valor) {
    if (gpio_num < 0) return;
    char path[128];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%d/value", gpio_num);
    FILE *val = fopen(path, "w");
    if (val) {
        fprintf(val, "%d\n", valor ? 1 : 0);
        fclose(val);
    }
}
