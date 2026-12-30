#ifndef GPIO_H
#define GPIO_H

int gpio_init(void);
int gpio_configurar_saida(int bank, int pin);
void gpio_escrever(int gpio_num, int valor);

#endif
