/* FUN_002747f8: gira em direcao a um ponto com velocidade angular amortecida e limitada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Anim Anim;
typedef struct AnimVT {
    char p0[0x68];
    s16 d68; s16 i68; f32 (*dt)(void *);            /* 0x68 */
} AnimVT;
struct Anim { AnimVT *vt; };

typedef struct Actor Actor;
typedef struct ActorVT {
    char p0[8];
    s16 d8; s16 i8; f32 *(*pos)(void *);            /* 0x08 */
    char p10[0x140];
    s16 d150; s16 i150; Anim *(*anim)(void *);      /* 0x150 */
} ActorVT;
struct Actor {
    ActorVT *vt;
    s16 yaw;            /* 0x4 */
    char p6[0x72];
    f32 rate;           /* 0x78 */
    char p7C[0x28];
    s16 spin;           /* 0xA4 */
};

extern short FUN_00142d70(f32, f32);
extern f32 sqrtf(f32);        /* FUN_0036e610 */

#define VCALL(o, m, d) ((o)->vt->m((char *)(o) + (o)->vt->d))

s32 Creature_v48(Actor *self, s32 mode, BYREF_PARAM(V3, target)) { BYREF_LOCAL(V3, target)
    s32 max;
    s32 a;
    s16 d;
    f32 dy;
    Anim *m;

    max = (s32)(self->rate * 1092.2667f);
    dy = target.y - VCALL(self, pos, d8)[1];
    a = FUN_00142d70(dy, target.x - VCALL(self, pos, d8)[0]);
    if (mode == 1)
        a += 0x8000;
    d = a - self->yaw;
    self->spin += (s32)((f32)d * 0.075f);
    self->spin -= (s32)(sqrtf(0.3f) * (f32)self->spin);
    if (max < self->spin)
        self->spin = max;
    else if (self->spin < -max)
        self->spin = -max;
    m = VCALL(self, anim, d150);
    self->yaw += (s32)((f32)self->spin * m->vt->dt((char *)m + m->vt->d68));
    return d;
}
