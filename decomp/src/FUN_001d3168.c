/* Passo de um estado do heroi: espera o quadro de fim e a altura, depois marca como concluido. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Phys { char pad[0x390]; V3 vel; } Phys;
typedef struct Hero {
    VEnt *vt;
    char pad4[0x498];
    Phys *phys;     /* 0x49C */
} Hero;
typedef struct Self {
    Hero *hero;     /* 0x00 */
    s32 f4;
    s32 end;        /* 0x08 */
    s32 fC;
    s32 hit;        /* 0x10 */
    s32 done;       /* 0x14 */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAA60;
extern char D_003D7FF0[];

extern void FUN_001c5478(Hero *hero, s32 a, s32 b, s32 c);
extern void FUN_001c8b68(Hero *hero);
extern void debug_print(s32 mask, const char *msg, s32 t);

static inline V3 *get_pos(Hero *h) {
    VEnt *e = &h->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline Obj *get_sub(Hero *h) {
    VEnt *e = &h->vt[39];
    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline f32 sub_height(Obj *o) {
    VEnt *e = &o->vt[16];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void PlayerStateDeath_v3(Self *self, s32 arg) {
    if (self->done != 0) {
        return;
    }
    FUN_001c5478(self->hero, 5, arg, 0);
    if (D_003F736C == self->hit) {
        FUN_001c8b68(self->hero);
    }
    if (D_003F736C < self->end) {
        return;
    }
    if (D_003FAA60 & 0x400) {
        debug_print(2, D_003D7FF0, D_003F736C);
        self->done = 1;
    } else {
        V3 *pos = get_pos(self->hero);

        if (pos->z <= sub_height(get_sub(self->hero))) {
            if (self->hero->phys != 0) {
                V3 zero;

                v3_zero(&zero);
                self->hero->phys->vel = zero;
            }
            debug_print(2, D_003D7FF0, D_003F736C);
            self->done = 1;
        }
    }
}
