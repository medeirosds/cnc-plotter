#ifndef STEPPER_H
#define STEPPER_H

int stepper_init(void);
void stepper_mover_para(long alvo_x, long alvo_y, int delay_us);
void stepper_zerar_origem(void);
void stepper_desligar(void);

#endif
