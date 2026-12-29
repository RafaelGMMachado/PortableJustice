/* FUN_0027b9a0: devolve o indice do osso do modelo mais proximo do ponto dado. Nomes sao
 * hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFP)(void *);
typedef s64 (*PFL)(void *);
typedef V3 *(*PFV)(void *);
typedef f32 (*PFF)(void *);

typedef struct Info {
    s32 f0;
    s32 count;
    s32 best;
    s32 fC;
} Info;

extern s32 FUN_00180d48(void *);
extern void FUN_00180e30(void *, s64);
extern s32 FUN_00180e10(void *, s32);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, void *, s32, f32);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s64 vmask(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFL)e->f)((char *)o + e->d); }
static inline V3 *vpos(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFV)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }

static inline void v3zero(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return __builtin_sqrtf(dx * dx + dy * dy + dz * dz);
}

s32 FUN_0027b9a0(void *self, V3 *pos)
{
    V3 p;
    V3 *pp = &p;
    V3 joint;
    V3 at;
    s32 hit;
    s32 count, near;
    void *model;
    f32 best;
    s32 i;

*pp = *pos; if (!self) return 0; count = 0;
    model = vget(vget(self, 0x138), 0x10);
    if (model) {
        count = FUN_00180d48(model);
    }
    if (!count) return 0; i = 0;
    near = 0;
    best = 100000000.0f;
    FUN_00180e30(model, vmask(vget(self, 0x138), 0x30));
    for (; i < count; i++) {
        v3zero(&joint);
        if (FUN_00180e10(model, i)) {
            void *bone = vget(vget(vget(self, 0x120), 0x40), 0x58);
            void *rot;
            f32 d;

            at = *vpos(self, 8);
            rot = vget(self, 0x18);

            FUN_00180f88(model, bone, &at, rot, i, &joint, &hit, 0, vflt(self, 0x78));
            d = dist(pp, &joint);
            if (d < best) {
                near = i;
                best = d;
            }
        }
    }
    return near;
}
