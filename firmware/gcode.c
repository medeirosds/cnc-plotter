#include "gcode.h"
#include "config.h"
#include "stepper.h"
#include "servo.h"
#include "oled.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static long mm_para_passos(float mm, float passos_por_mm) {
    float val = mm * passos_por_mm;
    return (long)(val >= 0.0f ? val + 0.5f : val - 0.5f);
}

static int ler_parametro(const char *linha, char letra, float *saida) {
    const char *p = linha;
    while (*p) {
        if (*p == ';' || *p == '(') return 0;
        if (toupper((unsigned char)*p) == letra) {
            char *fim = NULL;
            float val = strtof(p + 1, &fim);
            if (fim != p + 1) {
                *saida = val;
                return 1;
            }
        }
        p++;
    }
    return 0;
}

int gcode_executar_arquivo(const char *caminho) {
    FILE *fp = fopen(caminho, "r");
    if (!fp) return -1;

    fseek(fp, 0, SEEK_END);
    long total_bytes = ftell(fp);
    rewind(fp);

    int modo_absoluto = 1;
    float cur_x_mm = 0.0f;
    float cur_y_mm = 0.0f;
    float cur_z_mm = 5.0f;
    int delay_us = STEP_DELAY_US;

    int ultima_pct = -1;
    char linha[256];
    char texto_oled[32];

    stepper_zerar_origem();
    servo_subir();

    while (fgets(linha, sizeof(linha), fp)) {
        float g_val = -1.0f;
        float m_val = -1.0f;

        if (ler_parametro(linha, 'M', &m_val)) {
            int m = (int)m_val;
            if (m == 2 || m == 30) break;
        }

        if (ler_parametro(linha, 'G', &g_val)) {
            int g = (int)g_val;
            if (g == 90) {
                modo_absoluto = 1;
            } else if (g == 91) {
                modo_absoluto = 0;
            } else if (g == 28) {
                servo_subir();
                cur_x_mm = 0.0f;
                cur_y_mm = 0.0f;
                stepper_mover_para(0, 0, STEP_DELAY_US);
            } else if (g == 0 || g == 1) {
                float x = cur_x_mm, y = cur_y_mm, z = cur_z_mm, f = 0.0f;
                int tem_x = ler_parametro(linha, 'X', &x);
                int tem_y = ler_parametro(linha, 'Y', &y);
                int tem_z = ler_parametro(linha, 'Z', &z);
                int tem_f = ler_parametro(linha, 'F', &f);

                if (tem_f && f > 0.0f) {
                    float passos_seg = (f / 60.0f) * STEPS_PER_MM_X;
                    if (passos_seg > 1.0f) {
                        delay_us = (int)(1000000.0f / passos_seg);
                        if (delay_us < 1800) delay_us = 1800;
                        if (delay_us > 10000) delay_us = 10000;
                    }
                }

                if (tem_z) {
                    cur_z_mm = modo_absoluto ? z : (cur_z_mm + z);
                    if (cur_z_mm <= 0.0f) servo_descer();
                    else servo_subir();
                }

                if (tem_x || tem_y) {
                    if (tem_x) cur_x_mm = modo_absoluto ? x : (cur_x_mm + x);
                    if (tem_y) cur_y_mm = modo_absoluto ? y : (cur_y_mm + y);

                    long px = mm_para_passos(cur_x_mm, STEPS_PER_MM_X);
                    long py = mm_para_passos(cur_y_mm, STEPS_PER_MM_Y);
                    int vel = (g == 0) ? STEP_DELAY_US : delay_us;
                    stepper_mover_para(px, py, vel);
                }
            }
        }

        if (total_bytes > 0) {
            long lido = ftell(fp);
            int pct = (int)((lido * 100L) / total_bytes);
            if (pct > 100) pct = 100;

            if (pct != ultima_pct) {
                ultima_pct = pct;
                snprintf(texto_oled, sizeof(texto_oled), "PROGRESSO: %d%%", pct);
                oled_escrever("IMPRIMINDO...", texto_oled);
            }
        }
    }

    fclose(fp);
    servo_subir();
    stepper_mover_para(0, 0, STEP_DELAY_US);
    return 0;
}
