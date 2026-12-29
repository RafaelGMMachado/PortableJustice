#include "../include/function_names.h"
#include "../include/common.h"

/* Atualização de um objeto com temporizador, máscara de botões do herói e sons. */

typedef struct V3 {
    f32 x, y, z;
} V3;

struct Self;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Self {
    VEnt *vt;           /* 0x00 */
    char pad04[0x54];
    union {             /* 0x58 */
        s64 flags;
        struct { s32 lo; s32 ids[13]; } w;
    } u;
    f32 rate;           /* 0x90 */
    f32 timer;          /* 0x94 */
    char pad98[0x28];
    u8 count;           /* 0xC0 */
} Self;

typedef struct Actor {
    char pad000[0x784];
    s32 state;          /* 0x784 */
    char pad788[4];
    s32 f78C;           /* 0x78C */
} Actor;

struct Hero {
    char pad00[0x6C];
    Actor *actor;       /* 0x6C */
    char pad70[0x48];
};

typedef struct Pad {
    char pad00[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
} Pad;

extern struct Hero D_006C2D60[];
extern s32 D_003A9EB8[];
extern s32 D_003F7604;
extern char D_003F96D8[];
extern char D_003E3898[];
extern char D_003E38B0[];
extern char D_003E38C8[];

extern void FUN_00273698(Self *, s32);
extern void FUN_00273820(Self *, s32);
extern Pad *player_pad_input(s32);
extern void *lump_get_entry(const char *, const char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);

static inline void play(Self *self, const char *group, const char *name) {
    void *snd = lump_get_entry(group, name, 1);
    VEnt *e = &self->vt[1];
    V3 pos = *((V3 *(*)(void *))e->fn)((char *)self + e->delta);
    FUN_001a4640(snd, &pos, 1.0f);
}

static inline s32 ne(s32 a, s32 b) {
    return a != b;
}

static inline s32 busy(Actor *a) {
    return ne(a->state, 0x12) || ne(a->f78C, -1);
}

static inline void slow(Self *self) {
    self->count = 0;
    if (D_003F7604 < 3) {
        self->rate *= 0.85f;
    }
}

void FUN_00272ed8(Self *self) {
    Pad *pad;
    s32 held;
    s32 n;

    if (busy(D_006C2D60[(s32)(self->u.flags >> 1) & 1].actor)) {
        FUN_00273698(self, 0);
    }
    pad = player_pad_input((s32)(self->u.flags >> 1) & 1);
    held = pad->f10;
    held &= 0xFFFF06FF;
    if (self->timer <= 0.0f) {
        if (++self->count >= 4) {
            slow(self);
        }
        FUN_00273820(self, 0);
        FUN_00273698(self, 1);
    }
    if (held != 0) {
        n = (s32)(self->u.flags >> 6) & 0xF;
        if (!(held & D_003A9EB8[self->u.w.ids[n] - 0x7B])) {
            FUN_00273820(self, 0);
            self->count++;
            play(self, D_003F96D8, D_003E3898);
            if (self->count >= 4) {
                slow(self);
            }
            FUN_00273698(self, 1);
        } else {
            self->u.flags = (self->u.flags & ~0x3C0) | (((n + 1) & 0xF) << 6);
            if (((s32)(self->u.flags >> 6) & 0xF) == ((s32)(self->u.flags >> 2) & 0xF)) {
                play(self, D_003F96D8, D_003E38B0);
                FUN_00273820(self, 1);
                FUN_00273698(self, 1);
            } else {
                play(self, D_003F96D8, D_003E38C8);
            }
        }
    }
    pad->f10 &= ~0xF0;
    pad->fC &= ~0xF0;
    pad->f14 &= ~0xF0;
    if (self->timer > 0.0f) {
        self->timer -= self->rate;
    }
}
