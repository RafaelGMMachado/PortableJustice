/* FUN_0024a650: SpellColdBreath, refaz o cone do sopro: alcance pelo tempo decorrido, eixo pela direcao do dono
   e as duas bordas pelo angulo. Devolve a fracao do tempo de abertura (0..1). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; s32 (*f)(void *); } VE;

typedef struct Info { char name[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct Owner { VE *vt; } Owner;

typedef struct ColdBreath {
    char p0[8];
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x3C - 0x14];
    V3 org;                 /* 0x3C */
    V3 a;                   /* 0x48 */
    V3 b;                   /* 0x54 */
    V3 c;                   /* 0x60 */
    V3 spread;              /* 0x6C */
    f32 rate;               /* 0x78 */
    f32 range;              /* 0x7C */
    char p80[4];
    f32 angle;              /* 0x84 */
    s32 start;              /* 0x88 */
    s32 stop;               /* 0x8C */
} ColdBreath;

typedef struct CheatLevel { s32 n; } CheatLevel;

extern s32 D_003F736C;
extern CheatLevel D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003F8978[];

extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_001f48e0(V3 *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline V3 v3_norm(V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return *v;
}

/* o nivel forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(ColdBreath *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Info *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->kind, info->name, stat, table);
}

static inline s32 o_yaw(Owner *o) { return o->vt[3].f((char *)o + o->vt[3].d); }

f32 FUN_0024a650(ColdBreath *self, V3 *org, V3 *dir, V3 *b, V3 *c)
{
    f32 k;
    s32 yaw;
    s32 dt = D_003F736C - self->start;

    if (D_003F736C < self->stop)
        k = (f32)dt / (f32)(self->stop - self->start);
    else
        k = 1.0f;
    self->range = k * power_value(&self->sheet->info, D_003F8978, D_003A9DE8[(u8)get_level(self)]) * 12.0f;
    yaw = o_yaw(self->o);
    dir->z = 0.0f;
    dir->x = FUN_00142c98(yaw);
    dir->y = FUN_00142d50(yaw);
    {
        V3 u = v3_norm(dir);
    }
    FUN_001f48e0(dir, b, c, self->angle);
    self->spread.x = 0.0f;
    self->spread.y = 0.0f;
    self->spread.z = 1.0f;
    return k;
}
