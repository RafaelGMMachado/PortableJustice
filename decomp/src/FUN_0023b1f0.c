/* FUN_0023b1f0: construtor da SpellSwordOfAtlantis (base FUN_0019f2c8, vtable D_003BB170). Começa a animação do
   golpe, solta o rastro, guarda a posição e a direção da lâmina e toca os dois sons. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8FA8, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor {
    char p000[0x260];
    void **bank;            /* 0x260 */
} Actor;

typedef struct Sword {
    char p00[8];
    s32 level;              /* 0x08 */
    void *def;              /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 blink;              /* 0x3C */
    V3 a;                   /* 0x40 */
    V3 b;                   /* 0x4C */
    void *anim;             /* 0x58 */
} Sword;

typedef struct Forced { s32 n; } Forced;

extern char D_003BB170[];
extern char *D_003A9E70[];
extern Forced D_003F7F60;
extern s32 D_003F736C;
extern char *D_003F8FA8;

extern void Spell_construct(Sword *, s32, Actor *, s32, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void FUN_0023c380(Sword *);
extern V3 FUN_001894d0(Actor *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Sword *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

Sword *SpellSwordOfAtlantis_construct(Sword *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    char *name;
    V3 t;
    V3 tip;

    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB170;
    self->state = 0;
    self->end = 0;
    self->ev = 0;
    self->blink = 1;
    v3_zero(&self->a);
    v3_zero(&self->b);
    self->anim = 0;
    name = D_003A9E70[get_level(self) - 1];
    self->end = D_003F736C + FUN_001f4ba0(o, name, name, 1, 0x802, &self->anim, 0.02f);
    FUN_0023c380(self);
    t = FUN_001894d0(self->o, 0);
    self->a = t;
    tip = FUN_001894d0(self->o, 18);
    v3_sub(&t, &tip, &self->a);
    self->b = t;
    self->f18 = 4;
    FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F8FA8, 1), self->o, 1.0f);
    FUN_001a43f8(lump_get_entry(*self->o->bank, name, 1), self->o, 1.0f);
    return self;
}
