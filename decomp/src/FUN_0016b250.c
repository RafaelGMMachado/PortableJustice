#include "../include/function_names.h"
typedef struct Hud {
    short t[2];
    char pad4[0x64 - 4];
    int alpha[2];
    char pad6C[0x70 - 0x6C];
    int x[2];
} Hud;

typedef struct Handle { void *p; } Handle;

extern Handle D_003FAD40;
extern Handle D_003FAD48;
extern void handle_set(void *, void *);

/* Os dois blocos são iguais no original. A duração tem de ser um "const int" declarado fora do if
 * (conversão para float em tempo de execução) e o divisor do passo uma variável comum (fica o
 * teste de divisão por zero, "break 7"). */
void FUN_0016b250(Hud *self)
{
    self->t[0]--;
    self->t[1]--;
    {
        const int time = 15;
        if (self->t[0] < 15) {
            float f = 1.0f - (float)self->t[0] / (float)time;
            self->alpha[0] = f * -128.0f + 128.0f;
            self->x[0] = f * 55.0f + -55.0f;
            if (self->t[0] < 0) {
                self->t[0] = 0;
                handle_set(&D_003FAD40, 0);
            }
        } else {
            int step;
            int dv = 15;
            step = 55 / dv;
            if (self->x[0] > -55)
                self->x[0] -= step;
        }
    }
    {
        const int time = 15;
        if (self->t[1] < 15) {
            float f = 1.0f - (float)self->t[1] / (float)time;
            self->alpha[1] = f * -128.0f + 128.0f;
            self->x[1] = f * 55.0f + -55.0f;
            if (self->t[1] < 0) {
                self->t[1] = 0;
                handle_set(&D_003FAD48, 0);
            }
        } else {
            int step;
            int dv = 15;
            step = 55 / dv;
            if (self->x[1] > -55)
                self->x[1] -= step;
        }
    }
}
