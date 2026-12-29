/* FUN_002330a0 (SpellPlasmaBolt): construtor: toca a animacao, marca os eventos dela, acende a mao com a cor do nivel e
   calcula o alcance. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellPlasmaBolt {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    V3 color;               /* 0x30 */
    s32 f3C;                /* 0x3C */
    u32 glow;               /* 0x40 */
    Handle target;          /* 0x44 */
    s32 f48;                /* 0x48 */
    f32 range;              /* 0x4C */
    void *anim;             /* 0x50 */
    s32 aim;                /* 0x54: eventos da animacao */
    s32 fire;               /* 0x58 */
    s32 smoke;              /* 0x5C */
} SpellPlasmaBolt;

typedef SpellPlasmaBolt Self;

extern VE D_003BACA8[];
extern char D_003DE908[];
extern char D_003DE8F8[];
extern char D_003DE748[];
extern char D_003F8E68[];
extern char D_003DE780[];
extern char D_003DE790[];
extern char D_003F8978[];
extern V3 D_004D5838[];

extern S32Ref D_003F7F60;
extern S32Ref D_003F736C;
extern s32 D_003A9DE8[];
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void handle_set(Handle *, void *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void *, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void debug_print(s32, char *, ...);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

/* valor do poder no nivel atual */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline void o_68(void *o, u32 v) { VE *e = VENT(o, 0x68); ((void (*)(void *, u32))e->f)((char *)o + e->d, v); }

Self *SpellPlasmaBolt_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BACA8;
    v3_zero(&self->color);
    self->f3C = 0;
    self->target.p = 0;
    handle_set(&self->target, 0);
    self->f48 = 0;
    if (FUN_001f4ba0(self->o, D_003DE908, D_003DE8F8, 1, 0x806, &self->anim, 0.2f) <= 0)
        debug_print(0x1000, D_003DE748, self->o->f3DC ? D_003DE908 : D_003DE8F8, D_003F736C.v);
    self->aim = FUN_00108660(self->anim, 3, 0.28333333f);
    self->fire = FUN_00108660(self->anim, 3, 0.26666668f);
    self->smoke = FUN_00108660(self->anim, 3, 0.36666667f);
    FUN_001a43f8(lump_get_entry(D_003F8E68, D_003DE780, 1), o, 1.0f);
    self->glow = ((level(self) * 5 + 10) << 24) | 0x32E600;
    o_68(o_138(self->o), self->glow);
    self->color = D_004D5838[0];
    self->range = stat(self, D_003F8978) * 12.0f;
    if (self->range < 100.0f) {
        debug_print(0x1000, D_003DE790, level(self), 300.0, D_003F736C.v);
        self->range = 3600.0f;
    }
    return self;
}
