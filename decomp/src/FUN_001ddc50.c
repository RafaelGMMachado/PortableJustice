/* Entrada de um estado do heroi: log, caso especial do tipo 2 e encerramento de acao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Hero {
    VEnt *vt;               /* 0x000 */
    char pad4[0xC];
    u8 f10;                 /* 0x010 */
    char pad11[0x5B];
    s32 f6C;                /* 0x06C */
    char pad70[0x2F8];
    s32 kind;               /* 0x368 */
    char pad36C[0x42C];
    s32 state;              /* 0x798 */
} Hero;
typedef struct Self { Hero *hero; s32 start; } Self;
typedef struct Def { s32 type; char pad[0xB4]; } Def;

extern s32 D_003F736C;
extern char D_003D8790[];
extern Def D_006C2D60[];

extern void debug_print(s32 mask, const char *msg, s32 t);
extern s32 FUN_001ca4f0(Hero *hero);
extern void FUN_001ca728(Hero *hero);
extern void FUN_001caf90(Hero *hero, s32 v);
extern void FUN_001ca4e8(Hero *hero, s32 v);

static inline Obj *get_sub(Hero *h) {
    VEnt *e = &h->vt[39];
    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline s32 sub_flags(Obj *o) {
    VEnt *e = &o->vt[8];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void sub_set(Obj *o, s32 v) {
    VEnt *e = &o->vt[9];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

void PlayerStateNormal_v1(Self *self) {
    debug_print(0x400000, D_003D8790, D_003F736C);
    if (D_006C2D60[self->hero->kind].type == 2) {
        self->hero->f6C = 0;
        if (sub_flags(get_sub(self->hero)) & 1) {
            self->hero->f10 >>= 1;
        }
        sub_set(get_sub(self->hero), 0);
    }
    self->start = D_003F736C;
    if (FUN_001ca4f0(self->hero) == 2 || FUN_001ca4f0(self->hero) == 5 || self->hero->state == 2 ||
        self->hero->state == 5) {
        FUN_001ca728(self->hero);
        FUN_001caf90(self->hero, 0);
        FUN_001ca4e8(self->hero, 0);
    }
}
