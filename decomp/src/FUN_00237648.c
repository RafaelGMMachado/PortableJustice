/* FUN_00237648: construtor de SpellRainingArrows (base FUN_0019f2c8): prepara as flechas na mao, a animacao,
   o modelo da mira e poe a mira a frente do ator. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F8F30, 4");
asm(".extern D_003F8F3C, 4");
asm(".extern D_003F8F40, 4");
asm(".extern D_003F8F44, 4");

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

typedef V3 *(*PFPos)(void *);

extern char D_003BAFA8[], D_003DF170[], D_003DF180[];
extern s32 D_003F736C;
extern Nome D_003F8F30;
extern char *D_003F8F3C, *D_003F8F40, *D_003F8F44;

extern void Spell_construct(Spell *, s32, Actor *, s32, s32);
extern void FUN_001f7ac8(Bloco *, Actor *, void *, char *, char *, s32, s32, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_002388e0(Spell *, BYREF(V3));

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

/* escala so no plano do chao */
static inline void v3_scale_xy(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z); }

static inline V3 *actor_pos(Actor *o)
{
    VEnt *e = &o->vt[1];
    return ((PFPos)e->f)((char *)o + e->d);
}

static inline void bloco_init(Bloco *b, Actor *o)
{
    FUN_001f7ac8(b, o, *o->names, D_003F8F3C, D_003F8F40, 1, 5, 0xFA0);
}

Spell *SpellRainingArrows_construct(Spell *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    V3 v;
    V3 t;
    V3 dir;

    Spell_construct(self, a3, o, a5, 1);
    self->state = 0;
    self->vt = D_003BAFA8;
    self->flags.byte0 &= 0xC0;
    self->tEnd = 0;
    self->ev = 0;
    bloco_init(&self->b, self->o);
    v3_set(&self->pos, 0.0f, 0.0f, 0.0f);
    self->giro = 0;
    self->anim = 0;
    self->tex = 0;
    self->model = 0;
    self->som = -1;
    self->tEnd = D_003F736C + FUN_001f4ba0(self->o, D_003F8F30.s, D_003F8F30.s, 1, 0x806, &self->anim, 0.02f);
    self->ev = FUN_00108660(self->anim, 3, 4.0f / 30.0f);
    self->b.f0C = 1.25f;
    self->model = lump_get_entry(*self->o->names, D_003DF170, 1);
    self->tex = lump_get_entry(*self->o->names, D_003DF180, 1);
    self->pos = *actor_pos(self->o);
    {
        Actor *p = self->o;
        f32 s = FUN_00142c98(p->yaw);
        f32 c = FUN_00142d50(p->yaw);

        v3_set(&dir, s, c, 0.0f);
    }
    v3_scale_xy(&t, &dir, 80.0f);
    v3_scale_xy(&v, &t, 60.0f);
    FUN_002388e0(self, BYREF_ARG(v));
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F44, 1), self->o, 1.0f);
    self->tStart = -1;
    return self;
}
