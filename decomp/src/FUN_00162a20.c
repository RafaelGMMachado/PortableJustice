/* FUN_00162a20: ha um jogador (ou o ponto fixo da camera) a ate `r` de `p`, em x e y? Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Slot { char p00[0x6C]; Obj *obj; char p70[0x48]; } Slot;

extern s8 D_003F7D91;
extern s32 D_003F85F8;
extern V3 D_006BC900;
extern Slot D_006C2D60[];

#define POS(o) ({ Obj *o_ = (o); VE *e_ = &o_->vt[1]; ((V3 *(*)(void *))e_->f)((char *)o_ + e_->d); })

static inline Obj **obj_at(Obj **o, s32 i) { return (Obj **)((char *)o + i * sizeof(Slot)); }
static inline s32 near_point(const V3 *p, const V3 *c, f32 r)
{
    s32 ok = 0;

    if (p->x <= c->x + r && p->x >= c->x - r && p->y <= c->y + r && p->y >= c->y - r)
        ok = 1;
    return ok;
}

s32 FUN_00162a20(V3 *p, f32 r)
{
    s32 i;

    if (D_003F7D91)
        return near_point(p, &D_006BC900, r);
    for (i = 0; i < D_003F85F8; i++) {
        Slot *t = D_006C2D60;
        Obj **o = obj_at(&t->obj, i);

        if (*o && p->x <= POS(*o)->x + r && p->x >= POS(*o)->x - r && p->y <= POS(*o)->y + r
            && p->y >= POS(*o)->y - r)
            break;
    }
    return i != D_003F85F8;
}
