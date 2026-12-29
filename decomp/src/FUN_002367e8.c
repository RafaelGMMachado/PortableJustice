/* FUN_002367e8: construtor de SpellFireBowShot (base FUN_0019f2c8) (vtable D_003BAF10). Inicia o bloco em +0x40
   (FUN_001f7ac8), a animacao pelo modo, o gatilho e o som; devolve self. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Obj {
    char p000[0x260];
    void **mgr;
} Obj;

/* bloco em +0x40; o primeiro campo e o modo */
typedef struct Bloco {
    s32 modo;
    char p04[0x0C - 4];
    f32 f0C; /* +0x4C do objeto */
    char p10[0x18 - 0x10];
    s32 f18; /* +0x58 do objeto */
    char p1C[0x140 - 0x1C];
} Bloco;

typedef struct Self {
    char p00[8];
    s32 character;      /* +0x08 */
    void *def;          /* +0x0C */
    Obj *obj;           /* +0x10 */
    char p14[0x18 - 0x14];
    s32 f18;
    char p1C[0x2C - 0x1C];
    void *vt;           /* +0x2C */
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    Bloco b;            /* +0x40 */
    void *f180;
    s32 f184;
} Self;

asm(".extern D_003F8EF8, 4");
asm(".extern D_003F8F04, 4");
asm(".extern D_003F8F1C, 4");
asm(".extern D_003F8F14, 4");
asm(".extern D_003F8F18, 4");

extern char D_003BAF10[];
extern s32 D_003F736C;
extern char *D_003F8EF8;
extern char *D_003F8F04;
extern char *D_003F8F1C;
extern char *D_003F8F14;
extern char *D_003F8F18;

extern void Spell_construct(Self *, s32, Obj *, s32, s32);
extern void FUN_001f7ac8(Bloco *, Obj *, void *, char *, char *, s32, s32, s32);
extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Obj *, f32);

static inline char *nome_por_modo(s32 modo)
{
    return modo == 1 ? D_003F8EF8 : D_003F8F04;
}

/* o objeto entra como parametro a parte: assim o a0 e carregado antes da escolha dos nomes */
static inline s32 inicia_anim(Self *s, Obj *o)
{
    return FUN_001f4ba0(o, nome_por_modo(s->b.modo), nome_por_modo(s->b.modo), 1, 0x802, &s->f180, 0.02f);
}

static inline void bloco_init(Bloco *b, Obj *o)
{
    FUN_001f7ac8(b, o, *o->mgr, D_003F8F14, D_003F8F18, 1, 1, 0x1555);
}

Self *SpellFireBowShot_construct(Self *self, s32 a1, s32 a2, s32 a3, Obj *obj, s32 a5)
{
    Spell_construct(self, a3, obj, a5, 1);
    self->f30 = 0;
    self->f34 = 0;
    self->vt = D_003BAF10;
    self->f38 = 0;
    self->f3C = 0;
    bloco_init(&self->b, self->obj);
    self->f180 = 0;
    self->f184 = -1;
    self->f34 = D_003F736C + inicia_anim(self, self->obj);
    self->f38 = FUN_00108660(self->f180, 3, 0.12f);
    self->b.f0C = 1.25f;
    self->b.f18 |= 1;
    FUN_001a43f8(lump_get_entry(*self->obj->mgr, D_003F8F1C, 1), self->obj, 1.0f);
    self->f18 = 1;
    return self;
}
