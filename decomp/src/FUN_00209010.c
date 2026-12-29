/* FUN_00209010 (SpellFlashBang): desenha a granada no voo de 6 quadros, da mão do dono ao ponto de queda. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void *m_20(void *o) { VE *e = VENT(o, 0x20); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

typedef struct Mat34 { f32 m[12]; } Mat34;

extern s32 D_003F736C;

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern V3 FUN_00209958(SpellFlashBang *);
extern void *lib_memset(void *, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);

static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(*m)); }

void SpellFlashBang_v5(SpellFlashBang *self)
{
    V3 org;
    V3 p;
    V3 d;
    V3 t;
    V3 end;
    Mat34 m;
    f32 k;
    Mat34 *mp;

    if (self->model == 0 || self->ev38 != 0)
        return;
    if (D_003F736C < self->t0 + 6) {
        v3_set(&org, 0.0f, 0.0f, 0.0f);
        k = ((f32)D_003F736C - (f32)self->t0) / 6.0f;
        {
            void *md = m_10(o_138(self->o));

            p = *o_pos(self->o);
            FUN_0017e2c0(md, BYREF_ARG(p), o_yaw(self->o), &self->o->pool, 0, &org, 0, 1.0f);
        }
        end = FUN_00209958(self);
        v3_sub3(&t, &end, &org);
        v3_mul(&d, &t, k);
        v3_add3(&p, &org, &d);
        mzero(&m);
        mp = &m;
        {
            f32 s = FUN_00142c98(o_yaw(self->o));
            f32 c = FUN_00142d50(o_yaw(self->o));

            v3_set(&d, s, c, 0.0f);
        }
        FUN_00143180(mp, &p, &d, 1.0f);
        gs_send_registers(self->model, m_20(o_138(self->o)), 1, BYREF_ARG(p), mp, 0, -1, 0, 0);
    }
}
