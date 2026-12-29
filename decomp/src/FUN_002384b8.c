/* FUN_002384b8 (SpellRainingArrows): solta a rajada: toca efeito e sons e cria um projetil por flecha na
   mao, com o ponto mirado como alvo; da quinta rajada em diante a flecha muda de tipo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8F48, 4");

typedef struct Nome { char *s; } Nome;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 pad;                /* 0x368 */
    char p36C[0x38C];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;

/* bloco em 0x40: arcos/flechas desenhados na mao; o primeiro campo e o numero de pontos */
typedef struct Bloco {
    s32 n;
    char p04[8];
    f32 f0C;                /* 0x4C do objeto */
    char p10[0x128];
    void *model;            /* 0x178 */
    void *tex;              /* 0x17C */
} Bloco;

typedef union Flags {
    s32 w;
    u8 byte0;               /* os 6 bits usados */
    struct { u32 naMao : 1; u32 b1 : 1; u32 mira : 1; u32 rajada : 3; } b;
} Flags;

typedef struct Spell {      /* SpellRainingArrows */
    char p00[4];
    u32 seed;               /* 0x004 */
    s32 character;          /* 0x008 */
    Def *def;               /* 0x00C */
    Actor *o;               /* 0x010 */
    char p14[0x18];
    void *vt;               /* 0x02C */
    s32 state;              /* 0x030 */
    s32 tEnd;               /* 0x034 */
    s32 ev;                 /* 0x038 */
    Flags flags;            /* 0x03C */
    Bloco b;                /* 0x040 */
    V3 pos;                 /* 0x180: ponto mirado */
    s16 giro;               /* 0x18C */
    void *anim;             /* 0x190 */
    void *tex;              /* 0x194 */
    void *model;            /* 0x198 */
    s32 som;                /* 0x19C */
    s32 tStart;             /* 0x1A0 */
} Spell;

typedef struct Forced { s32 n; } Forced;

typedef struct Params { f32 speed; f32 spread; f32 f08; } Params;

typedef struct Weapon {
    s32 f00;
    Params *params;         /* 0x04 */
    s32 f08;
    s32 f0C;
    s32 f10;
    V3 alvo;                /* 0x14 */
    f32 raio;               /* 0x20 */
    s32 f24;
} Weapon;

typedef struct Proj {
    VEnt *vt;
    char p04[0x58 - 4];
    Weapon *weapon;         /* 0x58 */
    char p5C[0xB8 - 0x5C];
    f32 fB8;
} Proj;

typedef Parte *(*PFP)(void *);
typedef void (*PFVP)(void *, void *, V3 *);
typedef void (*PFR)(V3 *, void *);
typedef void *(*PFQ)(void *, void *);

extern s32 D_003F736C;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003DF1B8[], D_003DF210[], D_003DF228[], D_003DF240[], D_003F89A8[], D_003F8980[];
extern Nome D_003F8F48;

extern void FUN_0013eec8(Actor *, char *, char *, f32, void *, s32, f32, s32);
extern void FUN_001f8018(void *, s32, V3 *, V3 *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void *FUN_0017b380(s32);
extern Proj *ActorProjectile_construct_0027c0a8(void *, void *, V3 *, s32, V3 *, void *, void *, s32, char *);
extern f32 FUN_0019f790(Spell *);
extern void FUN_0027d468(Proj *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline V3 *v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
    return r;
}

static inline VEnt *vent(VEnt *vt, s32 off) { return (VEnt *)((char *)vt + off); }

static inline Parte *proj_parte(Proj *p)
{
    VEnt *e = vent(p->vt, 0x118);
    return ((PFP)e->f)((char *)p + e->d);
}

static inline u32 sorteia(Spell *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 randf(Spell *self) { return (f32)(s32)sorteia(self) * 0.0000152587890625f; }

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Spell *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void FUN_002384b8(Spell *self)
{
    V3 pos;
    V3 dir;
    V3 vel;
    V3 tmp;
    s32 i;

    FUN_0013eec8(self->o, D_003DF1B8, D_003DF210, 2.0f, &self->pos, 0, 0.0f, 0);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&dir, 0.0f, 0.0f, 0.0f);
    self->flags.b.rajada++;
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F48.s, 1), self->o, 1.0f);
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003DF228, 1), self->o, 1.0f);
    if (self->tStart < 0)
        self->tStart = D_003F736C;
    for (i = 0; i < self->b.n; i++) {
        Proj *shot;

        FUN_001f8018(&self->b, i, &pos, &dir);
        shot = ActorProjectile_construct_0027c0a8(FUN_0017b380(0xD0), self->o, &pos, -1, &dir, self->b.model, self->b.tex, 0x2E, D_003DF240);
        {
            Parte *q = proj_parte(shot);
            V3 *pt = &tmp;
            VEnt *e = vent(q->vt, 0x30);
            char *t = (char *)q + e->d;
            Parte *r = proj_parte(shot);
            VEnt *g = vent(r->vt, 0x28);

            ((PFR)g->f)(pt, (char *)r + g->d);
            ((PFVP)e->f)(t, shot, v3_scale(&vel, &tmp, 1000.0f));
        }
        shot->weapon->params->speed = 1000.0f;
        FUN_0027d468(shot, FUN_0019f790(self));
        FUN_00188fd0(shot, actor_get_flags(shot) | ((s64)0x8000 << 20));
        if (randf(self) < power_value(&self->def->info, D_003F89A8, D_003A9DE8[(u8)get_character(self)]))
            shot->weapon->f08 |= 0x100;
        shot->fB8 = 1.25f;
        {
            Weapon *w = shot->weapon;

            w->alvo = self->pos;
            w->raio = power_value(&self->def->info, D_003F8980, D_003A9DE8[(u8)get_character(self)]) * 12.0f;
            if ((u32)self->flags.b.rajada > 4) {
                w->f24 = 1;
                w->f08 &= 0xFFFFFFFE;
                w->params->f08 += 10.0f;
            }
        }
    }
}
