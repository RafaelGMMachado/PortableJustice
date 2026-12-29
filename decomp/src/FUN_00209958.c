/* FUN_00209958 (SpellFlashBang): ponto de queda da granada: 36 unidades à frente do dono, na altura do chão. Nomes são
 * hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellFlashBang {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    f32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    void *model;            /* 0x30: granada */
    void *anim;             /* 0x34 */
    s32 ev38;               /* 0x38: evento do arremesso */
    s32 ev3C;               /* 0x3C: evento do som */
    s32 t0;                 /* 0x40: quadro do arremesso */
} SpellFlashBang;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

extern void *D_003F7368;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001b5000(void *, V3 *);

V3 FUN_00209958(SpellFlashBang *self)
{
    V3 r;
    V3 d;
    V3 t;
    V3 *p = o_pos(self->o);
    f32 s = FUN_00142c98(o_yaw(self->o));
    f32 c = FUN_00142d50(o_yaw(self->o));

    v3_set(&t, s, c, 0.0f);
    v3_mul(&d, &t, 36.0f);
    v3_add3(&r, p, &d);
    r.z = FUN_001b5000(D_003F7368, &r);
    return r;
}
