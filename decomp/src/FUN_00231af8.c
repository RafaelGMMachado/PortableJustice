/* FUN_00231af8 (SpellGrinders): matriz de um dos dois discos, girando com o tempo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Mat33 { f32 m[9]; } Mat33;
typedef struct Mat34 { V3 x, y, z, p; } Mat34;
/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x38C];
    char f6F8[0x138];       /* 0x6F8 */
    Comp *f830;             /* 0x830 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Model { char p00[0x4A]; s8 f4A; } Model;
typedef struct Handle { void *p; } Handle;
/* luz com emissor preso */
typedef struct Emit { s32 f0; s32 on; char p08[0x28]; V3 pos; char p3C[0x34]; } Emit;
typedef struct Light { char p00[0x58]; Emit e; } Light;
typedef struct SpellGrinders {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 fxA;                /* 0x44 */
    s32 fxB;                /* 0x48 */
    s32 fxC;                /* 0x4C */
    Model *model;           /* 0x50 */
    void *tex;              /* 0x54 */
    char p58[4];
    char mtx[0x30];         /* 0x5C */
    f32 size;               /* 0x8C */
    s32 tStart;             /* 0x90 */
    s32 len;                /* 0x94 */
    s32 snd;                /* 0x98 */
    V3 tipA;                /* 0x9C */
    V3 tipB;                /* 0xA8 */
    Handle target;          /* 0xB4 */
    s32 hit;                /* 0xB8 */
    s32 oldHit;             /* 0xBC */
    Light lightA;           /* 0x0C0 */
    Light lightB;           /* 0x188 */
    s32 count;              /* 0x250 */
} SpellGrinders;
typedef SpellGrinders Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003F8970[];
extern s32 D_003F736C;
extern void *lib_memset(void *, s32, s32);
extern f32 lib_cosf(f32); /* cosseno */
extern f32 lib_sinf(f32); /* seno */
extern void FUN_00141040(Mat33 *, Mat33 *, Mat33 *);
extern void FUN_00141f40(Mat34 *, Mat33 *, V3 *);

static inline void m33_clear(Mat33 *q) { lib_memset(q, 0, sizeof(Mat33)); }
static inline void m34_clear(Mat34 *q) { lib_memset(q, 0, sizeof(Mat34)); }
#define M33_SET(q, a0, b0, c0, d0, e0, f0, g0, h0, i0)                \
    {                                                                 \
        (q).m[0] = a0; (q).m[1] = b0; (q).m[2] = c0;                  \
        (q).m[3] = d0; (q).m[4] = e0; (q).m[5] = f0;                  \
        (q).m[6] = g0; (q).m[7] = h0; (q).m[8] = i0;                  \
    }
#define ROT_Z(q, ang)                                                 \
    {                                                                 \
        f32 c_ = FUN_0036d168(ang);                                   \
        f32 s_ = FUN_0036d338(ang);                                   \
                                                                      \
        M33_SET(q, c_, -s_, 0.0f, s_, c_, 0.0f, 0.0f, 0.0f, 1.0f);    \
    }
#define ROT_X(q, ang)                                                 \
    {                                                                 \
        f32 c_ = FUN_0036d168(ang);                                   \
        f32 s_ = FUN_0036d338(ang);                                   \
                                                                      \
        M33_SET(q, 1.0f, 0.0f, 0.0f, 0.0f, c_, -s_, 0.0f, s_, c_);    \
    }

Mat34 FUN_00231af8(Self *self, s32 side, V3 *at)
{
    V3 pos;
    Mat33 a, b, c, r;
    Mat34 m;
    f32 s = -1.0f;
    f32 spin, tilt, quarter;

    if (!side)
        s = 1.0f;
    pos = *at;
    spin = s * 6.0f * stat(self, D_003F8970) * (f32)(D_003F736C % 360);
    if (self->hit)
        spin *= 0.6f;
    tilt = s * 55.0f;
    m33_clear(&a);
    {
    f32 aa, bb;
    aa = spin * 0.017453292f;
    m33_clear(&b);
    bb = tilt * 0.017453292f;
    quarter = 1.5707964f;
    m33_clear(&c);
    ROT_Z(a, aa);
    ROT_X(b, quarter);
    ROT_Z(c, bb);
    }
    r = a;
    FUN_00141040(&r, &a, &b);
    FUN_00141040(&r, &r, &c);
    m34_clear(&m);
    FUN_00141f40(&m, &r, &pos);
    return m;
}
