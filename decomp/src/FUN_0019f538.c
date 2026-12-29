/* FUN_0019f538: soma um ganho ao medidor do personagem, com teto. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct { char pad000[0x378]; VEnt *vt; } Part;
typedef struct { char pad000[0x368]; s32 id; } Actor;
typedef struct { char pad00[8]; s32 kind; Part *part; Actor *actor; } Self;
typedef struct { char pad00[0x44]; f32 value; f32 max; char pad4C[0xB8 - 0x4C]; } Slot;
typedef f32 (*PFF)(void *, s32, s32);

extern s32 D_003F7F60;
extern Slot D_006C2D60[];

static inline f32 *at(f32 *b, s32 i) /* campo do elemento i, a partir do campo do elemento 0 */ { return (f32 *)((char *)b + i * (s32)sizeof(Slot)); }

static inline s32 pick(s32 k)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5) {
        k = D_003F7F60;
    }
    return k;
}

static inline f32 gain(Part *p, s32 kind, s32 id)
{
    VEnt *e = &p->vt[4];
    return ((PFF)e->f)((char *)p + e->d, kind, id);
}

void FUN_0019f538(Self *self)
{
    s32 id = self->actor->id;
    f32 g = gain(self->part, pick(self->kind), id);
    Slot *t = D_006C2D60;
    f32 *v = at(&t->value, id);

    *v += g;
    if (*v > *at(&t->max, id)) {
        *v = *at(&t->max, id);
    }
}
