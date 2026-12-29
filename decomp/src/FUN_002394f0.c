/* FUN_002394f0: metodo de atualizacao do golpe. Encerra pelo relogio e, se marcado, dispara um
   projetil por ponto do bloco em +0x40 (posicao e direcao de FUN_001f8018). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef int s64 __attribute__((mode(DI))); typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Params { f32 speed; f32 spread; } Params;

typedef struct Dados { s32 v[14]; } Dados; /* 0x38 bytes copiados para a arma */

typedef struct Weapon {
    s32 f00;
    Params *params;     /* +0x04 */
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 f14;
    f32 f18;
    Dados dados;        /* +0x1C */
} Weapon;

typedef struct Proj {
    VEnt *vt;
    char p04[0x58 - 4];
    Weapon *weapon;     /* +0x58 */
} Proj;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info; /* +0x308 */
} Def;

/* bloco em +0x40: o primeiro campo e o numero de pontos */
typedef struct Bloco {
    s32 n;
    char p04[0x14 - 4];
    f32 dirz;           /* +0x54 do objeto */
} Bloco;

typedef struct Self {
    char p00[4];
    u32 seed;           /* +0x04 */
    s32 character;      /* +0x08 */
    Def *def;           /* +0x0C */
    void *obj;          /* +0x10 */
    char p14[0x30 - 0x14];
    s32 f30;
    s32 f34;
    char p38[0x3C - 0x38];
    s32 f3C;
    Bloco b;            /* +0x40 */
    char p58[0x5C - 0x58];
    Dados dados;        /* +0x5C */
    char p94[0x178 - 0x94];
    void *f178;
    void *f17C;
} Self;

typedef struct Forced { s32 n; } Forced;

typedef Parte *(*PFP)(void *);
typedef void (*PFVP)(void *, void *, V3 *);
typedef void (*PFR)(V3 *, void *);

extern s32 D_003F736C;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003DF440[];
extern char D_003F89A8[];
extern char D_003D8EA0[];

extern void FUN_001f8018(void *, s32, V3 *, V3 *);
extern void *FUN_0017b380(s32);
extern Proj *ActorProjectile_construct_0027c0a8(void *, void *, V3 *, s32, V3 *, void *, void *, s32, char *);
extern f32 FUN_0019f790(Self *);
extern f32 FUN_0019f848(Self *);
extern void FUN_0027d468(Proj *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
    return r;
}

static inline VEnt *vent(VEnt *vt, s32 off)
{
    return (VEnt *)((char *)vt + off);
}

static inline Parte *proj_parte(Proj *p)
{
    VEnt *e = vent(p->vt, 0x118);
    return ((PFP)e->f)((char *)p + e->d);
}

static inline u32 sorteia(Self *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 randf(Self *self)
{
    return (f32)(s32)sorteia(self) * 0.0000152587890625f;
}

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Self *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void FUN_002394f0(Self *self)
{
    V3 pos;
    V3 dir;
    V3 vel;
    V3 tmp;
    s32 i;

    if (self->f34 - 1 < D_003F736C)
        self->f30 = 3;
    if (self->f3C) {
        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        self->f3C = 0;
        v3_set(&dir, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < self->b.n; i++) {
            Proj *shot;

            FUN_001f8018(&self->b, i, &pos, &dir);
            dir.z = self->b.dirz;
            shot = ActorProjectile_construct_0027c0a8(FUN_0017b380(0xD0), self->obj, &pos, -1, &dir, self->f178,
                                self->f17C, 0x30, D_003DF440);
            {
                Parte *q = proj_parte(shot);
                V3 *pt = &tmp;
                VEnt *e = vent(q->vt, 0x30);
                char *t = (char *)q + e->d;
                Parte *r = proj_parte(shot);
                VEnt *g = vent(r->vt, 0x28);

                ((PFR)g->f)(pt, (char *)r + g->d);
                ((PFVP)e->f)(t, shot, v3_scale(&vel, &tmp, 800.0f));
            }
            shot->weapon->params->speed = 800.0f;
            FUN_0027d468(shot, FUN_0019f790(self));
            FUN_00188fd0(shot, actor_get_flags(shot) | ((s64)0x8000 << 20));
            if (randf(self) < power_value(&self->def->info, D_003F89A8, D_003A9DE8[(u8)get_character(self)]))
                shot->weapon->f08 |= 0x100;
            {
                Weapon *w = shot->weapon;

                w->f14 = power_value(&self->def->info, D_003D8EA0, D_003A9DE8[(u8)get_character(self)]);
                w->f18 = FUN_0019f848(self);
                w->dados = self->dados;
            }
        }
    }
}
