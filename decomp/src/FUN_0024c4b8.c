/* FUN_0024c4b8: guia o projetil: aponta para o alvo (handle em 0x34) ou gira o dono aos poucos
 * pela potencia do poder, e refaz o vetor de velocidade. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct Ref { char p0[0xC]; s32 fC; } Ref;
typedef struct H { Ref *p; } H;

typedef struct Proj {
    char p0[8];
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    char p10[0x20];
    void *o;            /* 0x30 */
    H target;           /* 0x34 */
    s16 yaw;            /* 0x38 */
    s16 yaw0;           /* 0x3A */
    V3 vel;             /* 0x3C */
} Proj;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFSet)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);

    return ((PFP)e->f)((char *)o + e->d);
}
static inline s32 o_yaw(void *o)
{
    VE *e = VENT(o, 0x18);

    return ((PFI)e->f)((char *)o + e->d);
}
static inline void o_set_yaw(void *o, s32 yaw)
{
    VE *e = VENT(o, 0x20);

    ((PFSet)e->f)((char *)o + e->d, yaw);
}

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E30[];

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *handle_target(H *);
extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_sub3(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

/* Normaliza no lugar e devolve a copia (retorno por valor do C++). */
static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

/* Mesma coisa com o destino por ponteiro: onde o retorno e descartado. */
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline s32 h_valid(H *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->fC != 0;
    return r;
}

static inline s32 level_of(s32 l)
{
    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power(Proj *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level_of(self->level)]);
}

void FUN_0024c4b8(Proj *self, s32 homing)
{
    V3 d;
    V3 t;

    if (homing && h_valid(&self->target)) {
        self->yaw = o_yaw(self->o);
        {
            V3 *p = o_pos(handle_target(&self->target));

            v3_sub3(&d, p, o_pos(self->o));
        }
        v3_norm(&t, &d);
        self->vel.x = FUN_00142c98(self->yaw);
        self->vel.y = FUN_00142d50(self->yaw);
        self->vel.z = d.z;
        v3_norm(&t, &self->vel);
    } else {
        f32 turn = 0.3f;
        s16 diff;

        diff = o_yaw(self->o) - self->yaw0;
        turn *= power(self, D_003D8E30);
        diff = (f32)diff * turn;
        self->yaw = diff + self->yaw;
        self->yaw0 = self->yaw;
        o_set_yaw(self->o, self->yaw);
        self->vel.x = FUN_00142c98(self->yaw);
        self->vel.y = FUN_00142d50(self->yaw);
        self->vel.z = 0.0f;
        d = v3_normalize(&self->vel);
    }
}
