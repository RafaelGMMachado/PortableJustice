/* FUN_00258c90: passo de rotacao em direcao a um ponto, amortecido e limitado pela taxa maxima. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct Motor Motor;
typedef struct MotorVT {
    char p0[0x18];
    s16 d18; s16 i18; f32 (*rate)(void *);          /* 0x18 */
    s16 d20; s16 i20; void (*set)(void *, s32);     /* 0x20 */
    s16 d28; s16 i28; s32 (*speed)(void *);         /* 0x28 */
} MotorVT;
struct Motor { MotorVT *vt; };

typedef struct Actor Actor;
typedef struct ActorVT {
    char p0[8];
    s16 d8; s16 i8; f32 *(*pos)(void *);            /* 0x08 */
    char p10[8];
    s16 d18; s16 i18; s32 (*yaw)(void *);           /* 0x18 */
    char p20[0x128];
    s16 d148; s16 i148; Motor *(*motor)(void *);    /* 0x148 */
} ActorVT;
struct Actor { ActorVT *vt; };

extern short FUN_00142d70(f32, f32);
extern f32 sqrtf(f32);        /* FUN_0036e610 */

#define VCALL(o, m, d) ((o)->vt->m((char *)(o) + (o)->vt->d))

s32 FUN_00258c90(Actor *self, f32 *target) {
    f32 k = 0.05f;
    Motor *m;
    s16 max;
    s16 d;
    f32 dy;

    m = VCALL(self, motor, d148);
    max = (s32)(VCALL(m, rate, d18) * 1092.2667f);
    dy = target[1] - VCALL(self, pos, d8)[1];
    d = FUN_00142d70(dy, target[0] - VCALL(self, pos, d8)[0]) - VCALL(self, yaw, d18);
    d = VCALL(m, speed, d28) + (s32)((f32)d * k);
    d = d - (s32)(sqrtf(0.2f) * (f32)d);
    if (max < d)
        d = max;
    else if (d < -max)
        d = -max;
    m->vt->set((char *)m + m->vt->d20, d);
    return d;
}
