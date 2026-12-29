#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; void *f; } VEnt;

struct N {
    struct N *next;
    struct N *prev;
    s8 unk8;
    char pad9[1];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    char pad1A[2];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
};

typedef struct {
    char *vt;
    char pad04[0xA4];
    struct N fx;
    V3 pos;
    f32 t;
} Self;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
typedef V3 *(*PFV)(void *);
typedef f32 (*PFF)(void *);

extern void FUN_00173128(struct N *);

static inline void fx_set(Self *self, V3 p, f32 r)
{
    struct N *n = &self->fx;
    s16 hi = self->t * 390.0f;
    s16 lo = self->t * 0.0f;

    self->pos = p;
    n->unk2C = 0.0f;
    n->unk1C = r;
    n->unk24 = r;
    n->unk20 = 1.0f / (r * r);
    n->unk28 = 1.0f / (r * r);
    n->unkA = lo;
    n->unkC = lo;
    n->unkE = hi;
    n->unk10 = lo;
    n->unk12 = lo;
    n->unk14 = lo;
    n->unk16 = hi;
    n->unk8 = 0;
    n->unk18 = lo;
    FUN_00173128(n);
}

void FUN_002fe828(Self *self)
{
    V3 v;

    if (self->t < 1.0f) {
        self->t += 0.03f;
        if (self->t > 1.0f)
            self->t = 1.0f;
    }
    v = *VCALL(PFV, self, 0x8);
    v.z += VCALL(PFF, self, 0x38) * 0.5f;
    fx_set(self, v, VCALL(PFF, self, 0x28) * 1.75f);
}
