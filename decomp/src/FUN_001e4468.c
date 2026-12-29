#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Poly1e4468 {
    VEnt *vtable;
} Poly1e4468;

typedef struct Vec1e4468 {
    s32 x;
    s32 y;
    s32 z;
} Vec1e4468;

typedef struct Owner1e4468 {
    VEnt *vtable;
    char pad4[0x4E4];
    char unk4E8[0x46];
    s8 unk52E;
} Owner1e4468;

typedef struct Obj1e4468 {
    Owner1e4468 *unk0;
    char pad4[0x14];
    Poly1e4468 *unk18;
    char pad1C[8];
    s32 unk24;
} Obj1e4468;

extern s64 actor_get_flags(void *);
extern s32 FUN_001e3638(Poly1e4468 *);
extern s32 FUN_001e4780(Obj1e4468 *);
extern void PlayerStateAttack_v3(void *, s32);

static inline Poly1e4468 *get_target(Poly1e4468 *p) {
    VEnt *e = &p->vtable[8];

    return ((Poly1e4468 *(*)(void *)) e->fn)((char *) p + e->delta);
}

static inline Vec1e4468 *get_pos(Poly1e4468 *p) {
    VEnt *e = &p->vtable[1];

    return ((Vec1e4468 *(*)(void *)) e->fn)((char *) p + e->delta);
}

typedef void (*SetPosFn)(void *, s32, Vec1e4468 *);

void PlayerBotStateAttack_v3(Obj1e4468 *self, s32 arg) {
    Poly1e4468 *t = get_target(self->unk18);
    Poly1e4468 *u;

    if (t != 0 && (actor_get_flags(t) & ((s64) 0xC008 << 20)) == 0) {
        if ((self->unk24 & 0x70) != 0 && self->unk0->unk52E == 0 && FUN_001e3638(self->unk18) == 0) {
            self->unk0->unk52E = FUN_001e4780(self);
        }
    } else {
        self->unk0->unk52E = 0;
    }
    u = get_target(self->unk18);
    if (u != 0) {
        Owner1e4468 *o = self->unk0;
        VEnt *e = &o->vtable[48];
        void *obj = (char *) o + e->delta;
        Vec1e4468 v = *get_pos(u);

        ((SetPosFn) e->fn)(obj, 0, &v);
    }
    PlayerStateAttack_v3(self->unk0->unk4E8, arg);
}
