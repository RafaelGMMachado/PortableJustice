/* FUN_0024dad0: SpellSGFlyingStrike, efeito do impacto num alvo: com a chance da tabela desloca o alvo 20
   unidades na direcao do voo, com um angulo sorteado; depois aplica o dano. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[9]; } Mat;
typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct VE { s16 d; s16 i; void *f; } VE; /* entrada da vtable do g++ 2.95 */
typedef struct Actor { char *vt; char p4[0x28]; s32 id; } Actor;

typedef struct FlyingStrike {
    char p0[4];
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    char p10[0x3C - 0x10];
    V3 vel;             /* 0x3C */
} FlyingStrike;

typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern char *D_003A9DE8[];
extern char D_003D8E90[], D_003E0D38[], D_003E0D68[];

extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void debug_print(s32, char *, ...);
extern void *lib_memset(void *, s32, u32); /* memset */
extern void FUN_00142f98(Mat *, s32);
extern void FUN_001424a8(V3 *, Mat *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_0024d870(FlyingStrike *, Actor *, f32);

static inline f32 frand(FlyingStrike *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* o nivel forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FlyingStrike *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Info *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->kind, info->p0, stat, table);
}

#define POWER(self, stat) power_value(&(self)->sheet->info, stat, D_003A9DE8[(u8)get_level(self)])

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

void FUN_0024dad0(FlyingStrike *self, s32 kind, Actor *t)
{
    Mat m;
    V3 v;
    V3 t40;
    s16 ang;

    if (!t)
        return;
    debug_print(0x40, D_003E0D38, t->id, D_003F736C);
    ang = (s32)(frand(self) * (75.0f * (65536.0f / 360.0f)) + 15.0f);
    if (frand(self) > POWER(self, D_003D8E90) * 50.0f) {
        f32 k = 1.0f;

        debug_print(0x40, D_003E0D68, t->id);
        lib_memset(&m, 0, sizeof(m));
        FUN_00142f98(&m, ang);
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        FUN_001424a8(&v, &m, &self->vel);
        v3_norm(&t40, &v);
        v3_scale(&v, k * 20.0f);
        {
            VE *e = VENT(t, 0x10);
            char *obj = (char *)t + e->d;

            v3_add(&t40, o_pos(t), &v);
            ((void (*)(void *, V3 *))e->f)(obj, &t40);
        }
    }
    FUN_0024d870(self, t, 1.0f);
}
