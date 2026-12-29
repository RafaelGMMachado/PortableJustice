/* FUN_00221ce0: construtor do SpellMirrorImage (base FUN_0019f2c8): numero de copias pelo nivel, modelo,
   estrelas (nivel 5) e som. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8CDC, 4");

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

typedef struct Handle { void *p; } Handle;

typedef struct Star {
    V3 pos;                 /* 0x00 */
    void *tex;              /* 0x0C */
    f32 dz;                 /* 0x10 */
} Star;

/* SpellMirrorImage (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x004 */
    s32 level;              /* 0x008 */
    Def *def;               /* 0x00C */
    Owner *obj;             /* 0x010 */
    char p14[0x24 - 0x14];
    s32 f24;                /* 0x024 */
    s32 f28;
    VE *vt;                 /* 0x02C */
    s32 state;              /* 0x030 */
    s32 time;               /* 0x034 */
    V3 pos[4];              /* 0x038: lugar de cada copia */
    s32 n;                  /* 0x068 */
    Star star[10];          /* 0x06C */
    Handle h;               /* 0x134 */
    void *model;            /* 0x138 */
    void *anim;             /* 0x13C */
    void *act;              /* 0x140 */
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

extern char D_003BA2E0[], D_003D8E40[], D_003DD5B0[], D_003DD5C0[], D_003DD5D0[];
extern char *D_003F8CDC;

extern void Spell_construct(Spell *, s32, Owner *, s32, s32);
extern void FUN_00390f08(V3 *);
extern void FUN_00390f20(Star *);
extern void handle_set(Handle *, void *);
extern void FUN_00221ee0(Spell *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);

static inline void h_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

Spell *SpellMirrorImage_construct(Spell *self, s32 a1, s32 a2, s32 a3, Owner *obj, s32 a5)
{
    s32 n;
    V3 *p;
    Star *s;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = (VE *)D_003BA2E0;
    self->state = 0;
    self->time = 0;
    p = self->pos;
    n = 3;
    do {
        FUN_00390f08(p);
        p++;
        n--;
    } while (n != -1);
    s = self->star;
    n = 9;
    do {
        FUN_00390f20(s);
        s++;
        n--;
    } while (n != -1);
    h_init(&self->h);
    self->model = 0;
    self->anim = 0;
    self->act = 0;
    self->n = (s32)VALUE(self, D_003D8E40);
    self->model = lump_get_entry(D_003DD5B0, D_003DD5C0, 1);
    self->anim = lump_get_entry(D_003DD5B0, D_003DD5D0, 1);
    if (get_level(self) >= 5)
        FUN_00221ee0(self);
    FUN_001a43f8(lump_get_entry(*self->obj->names, D_003F8CDC, 1), self->obj, 1.0f);
    return self;
}
