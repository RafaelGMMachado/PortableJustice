/* FUN_002b2088: liga ou desliga um efeito: ao desligar, avisa os jogadores, solta o som em
 * curso e toca outro na posicao do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; void (*fn)(void *, f32); } VSet;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;

typedef struct Player {
    char pad0[0x6C];
    Obj *obj;
    char pad70[0x48];
} Player;

typedef struct Self {
    Obj base;
    char pad4[0x94];
    s32 on;
    char pad9C[8];
    s32 sound;
    s32 fA8;
} Self;

extern Player D_006C2D60[];
extern s32 D_003F85F8;
extern char D_003E5A48[];
extern char D_003E5A70[];

extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline Obj *vobj(Obj *o, s32 off) {
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void vsetf(Obj *o, s32 off, f32 v) {
    VSet *e = (VSet *)(o->vt + off);

    e->fn((char *)o + e->delta, v);
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

void KryptoLaserTrap_v34(Self *self, s32 on) {
    s32 i;
    void *snd;
    V3 pos;

    if (on) {
        self->on = 1;
        return;
    }
    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].obj != 0) {
            vsetf(vobj(D_006C2D60[i].obj, 0x150), 0x70, 1.0f);
        }
    }
    self->on = 0;
    FUN_001a4038(self->sound);
    self->fA8 = 0;
    self->sound = -1;
    snd = lump_get_entry(D_003E5A48, D_003E5A70, 1);
    pos = *vpos(&self->base, 8);
    FUN_001a4640(snd, &pos, 1.0f);
}
