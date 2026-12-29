/* FUN_0021ef40: construtor da SpellFireBlast (base FUN_0019f2c8, vtable D_003BA1B0). Escolhe a animação e o tempo de
   carga pelo nível, toca o som e acende a luz da rajada. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **bank;            /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* luz ligada na grade do cenário */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellFireBlast (nome do RTTI) */
typedef struct FireBlast {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 rajada */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    s32 charge;             /* 0x3C: quadros de carga */
    s32 yaw;                /* 0x40 */
    V3 dir;                 /* 0x44 */
    V3 handL;               /* 0x50 */
    V3 handR;               /* 0x5C */
    V3 a;                   /* 0x68 */
    V3 b;                   /* 0x74 */
    Light light;            /* 0x80 */
} FireBlast;

typedef struct Forced { s32 n; } Forced;

asm(".extern D_003F8C9C, 4");

extern char D_003BA1B0[];
extern char D_003DD270[], D_003DD288[], D_003DD298[], D_003DD2B0[];
extern V3 D_004D5838;
extern Forced D_003F7F60;
extern char *D_003F8C9C;

extern void Spell_construct(FireBlast *, s32, Actor *, s32, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_00173128(Light *);

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FireBlast *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void light_ctor(Light *l)
{
    l->next = 0;
    l->prev = 0;
    v3_zero(&l->pos);
    l->b8 = 0;
    l->b9 = 0;
}

static inline void light_on(Light *l, V3 pos, f32 rad, s32 r, s32 g, s32 b, s32 a)
{
    f32 inv = 1.0f / (rad * rad);

    l->pos = pos;
    l->rad0 = rad;
    l->inv0 = inv;
    l->rad1 = rad;
    l->inv1 = inv;
    l->f2C = 1.0f;
    l->r0 = r;
    l->g0 = g;
    l->b0 = b;
    l->a0 = a;
    l->r1 = r;
    l->g1 = g;
    l->b1 = b;
    l->a1 = a;
    l->b8 = 0;
    FUN_00173128(l);
}

FireBlast *SpellFireBlast_construct(FireBlast *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = (VE *)D_003BA1B0;
    v3_zero(&self->dir);
    v3_zero(&self->handL);
    v3_zero(&self->handR);
    v3_zero(&self->a);
    v3_zero(&self->b);
    light_ctor(&self->light);
    self->f18 = 4;
    self->time = 0;
    self->phase = 0;
    if (get_level(self) < 4) {
        self->end = FUN_001f4ba0(self->o, D_003DD270, D_003DD288, 0, 0x802, 0, 0.05f);
        self->charge = 16;
    } else {
        self->end = FUN_001f4ba0(self->o, D_003DD298, D_003DD2B0, 0, 0x802, 0, 0.05f);
        self->charge = 30;
    }
    FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F8C9C, 1), self->o, 1.0f);
    light_on(&self->light, D_004D5838, 60.0f, 190, 63, 12, 36);
    return self;
}
