/* SpellWhirlwind: construtor. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

asm(".extern D_003F8DA8, 4");
asm(".extern D_003F8DB4, 4");
extern struct { s32 v; } D_003F7F60;
extern char *D_003F8DA8;
extern char *D_003F8DB4;
extern char D_003BA838[];
extern void *Spell_construct(Whirl *, s32, Owner *, s32, s32);
extern void handle_set(Handle *, void *);

extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);

extern char D_006C60C0[], D_006C6118[], D_006C6170[], D_006C61C8[], D_006C6220[];
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

static inline s32 level(s32 r)
{
    s32 v = r;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        v = D_003F7F60.v;
    return v;
}

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}

static inline void h_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

Whirl *SpellWhirlwind_construct(Whirl *self, s32 a1, s32 a2, s32 lv, Owner *owner, s32 id)
{
    s32 n;

    Spell_construct(self, lv, owner, id, 1);
    self->sound = -1;
    self->vt = D_003BA838;
    {
        Handle *h = self->target;
        s32 k = 31;

        do {
            h_init(h);
            h++;
            k--;
        } while (k != -1);
    }
    self->power = 1.0f;
    self->active = 0;
    self->state = 0;
    self->timer = 0;
    self->x7C = 8;
    self->x80 = 8;
    if (self->owner->alt)
        v_set1(self->owner, 49, 10);
    self->limit = FUN_001f4ba0(self->owner, D_003F8DA8, D_003F8DA8, 0, 0x802, 0, 0.05f);
    n = 0;
    self->x5C = 45;
    self->x44 = 10.0f;
    self->x34 = 6.0f;
    self->maxHealth = 30.0f;
    self->x48 = 1.3f;
    self->x4C = 10.0f;
    self->x64 = 0.4f;
    self->x60 = 0;
    switch (level(self->level)) {
    case 1:
        self->x54 = 12;
        self->x58 = 24;
        self->radius = 50.0f;
        self->x30 = 25.0f;
        self->x40 = 0.45f;
        self->x50 = 500.0f;
        n = 10;
        break;
    case 2:
        self->x54 = 13;
        self->x58 = 26;
        self->radius = 60.0f;
        self->x30 = 35.0f;
        self->x40 = 0.45f;
        self->x50 = 550.0f;
        n = 15;
        break;
    case 3:
        self->x54 = 14;
        self->x58 = 28;
        self->radius = 70.0f;
        self->x30 = 40.0f;
        self->x40 = 0.45f;
        self->x50 = 650.0f;
        n = 25;
        break;
    case 4:
        self->x54 = 15;
        self->x58 = 30;
        self->radius = 80.0f;
        self->x30 = 45.0f;
        self->x40 = 0.5f;
        self->x50 = 700.0f;
        n = 35;
        break;
    case 5:
        self->x54 = 16;
        self->x58 = 32;
        self->radius = 100.0f;
        self->x30 = 50.0f;
        self->x40 = 0.5f;
        self->x50 = 750.0f;
        n = 45;
        break;
    }
    FUN_0018b530(D_006C60C0, 35, 37, 20, 10, 129, 83, 55, 55.0f, 40.0f, 10.0f, 9, 0, 1, 6, 0);
    FUN_0018b530(D_006C6118, 35, 37, 20, 60, 95, 63, 35, 55.0f, 40.0f, 10.0f, 9, 0, 0, 6, 0);
    FUN_0018b530(D_006C6170, 35, 37, 20, n, 95, 63, 35, 45.0f, 35.0f, 0.0f, 3, 1, 0, 6, 0);
    FUN_0018b530(D_006C61C8, 0, 0, 0, 20, 0, 0, 0, 10.0f, 5.0f, 0.0f, 40, 0, 0, 6, 0);
    FUN_001a43f8(lump_get_entry(*self->owner->mgr, D_003F8DB4, 1), self->owner, 1.0f);
    return self;
}
