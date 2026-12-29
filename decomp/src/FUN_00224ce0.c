/* FUN_00224ce0: construtor do SpellProtect (base FUN_0019f2c8): carrega os recursos do escudo, cria a luz
   temporaria e toca dois sons. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8D10, 4");
asm(".extern D_003F8D14, 4");
asm(".extern D_003F8D18, 4");
asm(".extern D_003F8D1C, 4");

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

/* personagens achados em volta do dono */
typedef struct Node {
    struct Node *next;      /* 0x00 */
    char p04[0xC - 4];
    void *obj;              /* 0x0C */
} Node;

/* SpellProtect (nome do RTTI) */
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
    Node *list;             /* 0x30 */
    s32 phase;              /* 0x34: 0 ativo, 1 fim */
    s32 f38;                /* 0x38 */
    s32 f3C;                /* 0x3C */
    s32 f40;                /* 0x40 */
    s32 f44;                /* 0x44 */
    s32 f48;                /* 0x48 */
    Handle h;               /* 0x4C */
    s32 f50;                /* 0x50 */
    void *res;              /* 0x54 */
} Spell;

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

extern char D_003BA410[], D_003DD868[], D_003DD878[];
extern s32 D_003F6DEC;
extern struct { void *p; } D_003F8D10;
extern struct { s32 n; } D_003F8D14;
extern char *D_003F8D18, *D_003F8D1C;

extern void Spell_construct(Spell *, s32, Owner *, s32, s32);
extern void handle_set(Handle *, void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

static inline void h_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

Spell *SpellProtect_construct(Spell *self, s32 a1, s32 a2, s32 a3, Owner *obj, s32 a5)
{
    V3 pos;
    void *m, *s, *t;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = (VE *)D_003BA410;
    self->list = 0;
    self->phase = 0;
    self->f38 = 0;
    self->f3C = D_003F6DEC;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    h_init(&self->h);
    self->f50 = 0;
    self->res = 0;
    D_003F8D14.n++;
    self->res = lump_get_entry(*self->obj->names, D_003DD868, 1);
    if (!D_003F8D10.p)
        D_003F8D10.p = lump_get_entry(*self->obj->names, D_003DD878, 1);
    m = FUN_0017b380(0xC8);
    pos = *o_pos(obj);
    handle_set(&self->h, LightEffect_construct(m, &pos, 0, 0, 217.0f, 217.0f, 25.0f, 255.0f, 217.0f, 217.0f, 25.0f, 255.0f, 100.0f, 70.0f, 1.0f, 1.3333f));
    s = lump_get_entry(*self->obj->names, D_003F8D18, 1);
    t = lump_get_entry(*self->obj->names, D_003F8D1C, 1);
    FUN_001a43f8(s, self->obj, 1.0f);
    FUN_001a43f8(t, self->obj, 1.0f);
    return self;
}
