/* Interrompe a acao do heroi quando o estado permite e encerra o combo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Phys { char pad[0x390]; V3 vel; } Phys;
typedef struct Slot { f32 a, b, c, d, e; char pad[12]; } Slot;
typedef struct Hero {
    VEnt *vt;
    char pad4[0xB4];
    Slot slot[4];   /* 0xB8 */
    char pad138[0x244];
    f32 f37C;       /* 0x37C */
    char pad380[0x5C];
    s32 f3DC;       /* 0x3DC */
    char pad3E0[0xBC];
    Phys *phys;     /* 0x49C */
    char pad4A0[0x2E4];
    s32 kind;       /* 0x784 */
    char pad788[4];
    s32 mode;       /* 0x78C */
    char pad790[8];
    s32 state;      /* 0x798 */
    char pad79C[0x8C];
    f32 f828;       /* 0x828 */
} Hero;
typedef struct Self { Hero *hero; } Self;

extern f32 D_003F737C;

extern s32 FUN_001ca4f0(Hero *hero);
extern void FUN_001ca728(Hero *hero);
extern void FUN_001caf90(Hero *hero, s32 v);
extern void FUN_001ca4e8(Hero *hero, s32 v);

static inline s32 ne(s32 a, s32 b) {
    return a != b;
}

static inline s32 can_stop(Hero *h) {
    s32 m = h->mode;
    s32 r = 0;
    s32 one = 1;
    if (ne(m, 1) && ne(m, 2) && ne(m, 0x11) && ne(m, 9) && (m ^= 0xF)) r = one;
    return r;
}

static inline Obj *get_sub(Hero *h) {
    VEnt *e = &h->vt[35];
    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline void sub_set_speed(Obj *o, f32 v) {
    VEnt *e = &o->vt[10];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void PlayerBotStateNormal_v2(Self *self) {
    if (self->hero->kind == 8 && can_stop(self->hero)) {
        asm("" : : : "memory"); /* o jogo rele self->hero depois do teste */
        sub_set_speed(get_sub(self->hero), -D_003F737C / 60.0f);
        if (self->hero->phys != 0) {
            V3 zero;

            v3_zero(&zero);
            self->hero->phys->vel = zero;
        }
        self->hero->f3DC = 0;
    }
    if (FUN_001ca4f0(self->hero) == 0) {
        s32 i;

        for (i = 1; i < 4; i++) {
            self->hero->slot[i].a = self->hero->slot[i].c = 0.0f;
            self->hero->slot[i].e = 0.0f;
            self->hero->slot[i].b = self->hero->slot[i].d = 0.0f;
        }
        self->hero->f828 = 0.0f;
        self->hero->f37C = 0.0f;
    }
    if (FUN_001ca4f0(self->hero) == 2 || FUN_001ca4f0(self->hero) == 5 || self->hero->state == 2 ||
        self->hero->state == 5) {
        FUN_001ca728(self->hero);
        FUN_001caf90(self->hero, 0);
        FUN_001ca4e8(self->hero, 0);
    }
}
