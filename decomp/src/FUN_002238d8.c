/* FUN_002238d8: construtor do SpellPolymorph (base FUN_0019f2c8): raio maximo do poder, animacao, luz e
   dois sons. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8CF0, 4");
asm(".extern D_003F8CF4, 4");
asm(".extern D_003F8CF8, 4");
asm(".extern D_003F8CFC, 4");
asm(".extern D_003F8D00, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

/* luz ligada na grade do cenario */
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

/* SpellPolymorph (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 onda */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    Light light;            /* 0x3C */
    f32 radius;             /* 0x78 */
    s32 hits;               /* 0x7C */
} Spell;

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Spell *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

#define VALUE(s, stat) power_value(&(s)->def->info, stat, D_003A9DE8[(u8)get_level(s)])

extern char D_003BA378[], D_003F8980[];
extern V3 D_004D5838;
typedef struct NameRef { char *s; } NameRef;
extern NameRef D_003F8CF0, D_003F8CF4;
extern char *D_003F8CFC, *D_003F8D00;
extern struct { f32 v; } D_003F8CF8;

extern void Spell_construct(Spell *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern void FUN_00173128(Light *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void light_ctor(Light *l)
{
    l->next = 0;
    l->prev = 0;
    v3_zero(&l->pos);
    l->b8 = 0;
    l->b9 = 0;
}

static inline void light_on(Light *l)
{
    l->rad0 = 60.0f;
    l->inv0 = 0.000277777777f;
    l->rad1 = 60.0f;
    l->inv1 = 0.000277777777f;
    l->f2C = 1.0f;
    l->r0 = 120;
    l->g0 = 120;
    l->b0 = 50;
    l->a0 = 36;
    l->r1 = 120;
    l->g1 = 120;
    l->b1 = 50;
    l->a1 = 36;
    l->b8 = 0;
    FUN_00173128(l);
}

static inline void play(Owner *o, char *name)
{
    FUN_001a43f8(lump_get_entry(*o->names, name, 1), o, 1.0f);
}

Spell *SpellPolymorph_construct(Spell *self, s32 a1, s32 a2, s32 a3, Owner *obj, s32 a5)
{
    V3 t;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = (VE *)D_003BA378;
    light_ctor(&self->light);
    D_003F8CF8.v = VALUE(self, D_003F8980) * 12.0f;
    self->state = 3;
    self->phase = 0;
    self->time = 0;
    self->end = FUN_001f4ba0(self->obj, D_003F8CF4.s, D_003F8CF0.s, 0, 0x802, 0, 0.05f);
    t = D_004D5838;
    self->light.pos = t;
    light_on(&self->light);
    self->radius = 0.0f;
    FUN_001a43f8(lump_get_entry(*self->obj->names, D_003F8CFC, 1), self->obj, 1.0f);
    FUN_001a43f8(lump_get_entry(*self->obj->names, D_003F8D00, 1), self->obj, 1.0f);
    self->hits = 0;
    return self;
}
