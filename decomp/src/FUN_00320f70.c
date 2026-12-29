/* FUN_00320f70: gatilho por proximidade: mostra o aviso ao jogador perto e, no botao,
 * aciona o objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj {
    VEnt *vt;           /* 0x000 */
    char pad4[0x780];
    s32 state;          /* 0x784 */
} Obj;
typedef struct Self {
    VEnt *vt;
    char pad4[0x78];
    s32 active;         /* 0x7C */
    s32 start;          /* 0x80 */
    char pad84[8];
    f32 range2;         /* 0x8C */
} Self;
typedef struct Player {
    char pad0[0x6C];
    Obj *obj;           /* 0x6C */
    char pad70[0x48];
} Player;
typedef struct Pad { char pad0[0xC]; s32 a; s32 b; } Pad;

extern Player D_006C2D60[];
extern s32 D_003F85F8;
extern char D_003FA088[];
extern struct { s32 v[2]; } D_003FACF8;

extern s32 FUN_001889d8(void *, char *, s32);
extern s32 FUN_00184158(s32);
extern s32 FUN_00181f50(void *, s32);
extern s32 FUN_001ccca8(s32);
extern s32 actor_get_flags(Obj *);
extern Pad *player_pad_input(s32);
extern void FUN_00321208(Self *);
extern void FUN_00321380(Self *, s32);
extern void FUN_00321478(Self *, s32);

static inline V3 *getpos(void *o) {
    VEnt *e = &((Obj *)o)->vt[1];
    return ((V3 * (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3sub(V3 *o, V3 *a, V3 *b) {
    v3set(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline s32 alive(Obj *o) {
    return o->state != 8;
}

static inline s32 busy(Obj *o, s32 i) {
    s32 r = 0;

    if ((alive(o) && o->state != 0) || FUN_001ccca8(i))
        r = 1;
    return r;
}

void Teleporter_v23(Self *self) {
    s32 i;

    if (self->active == 0 && self->start != 0) {
        self->start = 0;
        if (FUN_00184158(FUN_001889d8(self, D_003FA088, 0)))
            self->active = 1;
    }
    if (!FUN_00181f50(self, 0x258) || self->active == 0)
        return;
    for (i = 0; i < D_003F85F8; i++) {
        Obj *o = D_006C2D60[i].obj;
        V3 *a;
        V3 d;

        if (busy(o, i))
            continue;
        if (actor_get_flags(o) & 0x800000)
            continue;
        a = getpos(o);
        v3sub(&d, a, getpos(self));
        if (d.x * d.x + d.y * d.y < self->range2) {
            Pad *p = player_pad_input(i);

            if ((p->a | p->b) & D_003FACF8.v[i]) {
                FUN_00321208(self);
                FUN_00321478(self, i);
                FUN_00321478(self, (i + 1) % 2);
                return;
            }
            FUN_00321380(self, i);
        } else {
            FUN_00321478(self, i);
        }
    }
}
