/* FUN_00234480 (SpellSledgeHammer): enquanto a onda nao comeca, desenha a marca girando no chao a frente do dono.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellSledgeHammer {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    f32 range;              /* 0x30 */
    s32 done;               /* 0x34 */
    s32 timer;              /* 0x38 */
    void *tex;              /* 0x3C */
    void *model;            /* 0x40 */
} SpellSledgeHammer;

typedef SpellSledgeHammer Self;

typedef struct Mat34 { f32 m[4][3]; } Mat34;
typedef struct Color { s16 r, g, b, a; } Color;

extern Color D_003F8E80[];
extern f32 FUN_001b5610(s32, V3 *, f32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_001430c8(Mat34 *, V3 *, s16, f32);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern void FUN_00172608(Color *);
extern void FUN_00172710(void);
extern void FUN_0017ea10(void);
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);

extern S32Ref D_003F736C;
extern s32 D_003F7368;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lib_memset(void *, s32, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(*m)); }

static inline f32 lerp(f32 a, f32 b, f32 t) { return (b - a) * t + a; }

void SpellSledgeHammer_v5(Self *self)
{
    V3 pos;
    union { V3 v; Color c; } u;
    V3 dir;
    Mat34 m;
    Mat34 n;

    if (!self->done) {
        f32 k = 1.0f - (f32)(self->timer - 0x11) / 10.0f;
        f32 size;
        V3 *p;

        if (1.0f < k)
            k = 1.0f;
        size = lerp(0.0f, 6.0f, k);
        p = o_pos(self->o);
        {
            Actor *o = self->o;

            v3_set(&dir, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
        }
        v3_mul(&u.v, &dir, self->range);
        {
            f32 x = p->x + u.v.x;
            f32 y = p->y + u.v.y;
            f32 z = p->z + u.v.z;

            pos.x = x;
            pos.y = y;
            pos.z = z;
        }
        if (!self->o->f3DC)
            pos.z = FUN_001b5610(D_003F7368, &pos, 60.0f) + 14.0f;
        mzero(&m);
        {
            Mat34 *pm = &m;
            Mat34 *pn;

            FUN_00140fb0(pm);
            FUN_001430c8(pm, &pos, D_003F736C.v * 250, size);
            mzero(&n);
            pn = &n;
            FUN_00140fb0(pn);
            FUN_00141bf0(pn, 1, -0x8000);
            FUN_00141618(pm, pn, pm);
            u.c = D_003F8E80[0];
            FUN_00172608(&u.c);
            FUN_00172710();
            FUN_0017ea10();
            gs_send_registers(self->model, self->tex, 1, BYREF_ARG(pos), pm, 0, -1, 0, 0);
        }
        FUN_0017ea50();
        FUN_00172898();
    }
}
