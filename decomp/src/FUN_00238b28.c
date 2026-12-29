/* FUN_00238b28: construtor derivado de FUN_0019f2c8 (vtable D_003BB040). Inicia o bloco em +0x40
   (FUN_001f7ac8), a animacao pelo modo, o gatilho e o som; devolve self. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info; /* +0x308 */
} Def;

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
    Def *def;           /* +0x0C */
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
} Self;

typedef struct Forced { s32 n; } Forced;

asm(".extern D_003F8F58, 4");
asm(".extern D_003F8F64, 4");
asm(".extern D_003F8F7C, 4");
asm(".extern D_003F8F74, 4");
asm(".extern D_003F8F78, 4");

extern char D_003BB040[];
extern char D_003D8E40[];
extern char *D_003A9DE8[];
extern Forced D_003F7F60;
extern s32 D_003F736C;
extern char *D_003F8F58;
extern char *D_003F8F64;
extern char *D_003F8F7C;
extern char *D_003F8F74;
extern char *D_003F8F78;

extern void Spell_construct(Self *, s32, Obj *, s32, s32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern void FUN_001f7ac8(Bloco *, Obj *, void *, char *, char *, s32, s32, s32);
extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Obj *, f32);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Self *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

static inline char *nome_por_modo(s32 modo)
{
    return modo == 1 ? D_003F8F58 : D_003F8F64;
}

/* o objeto entra como parametro a parte: assim o a0 e carregado antes da escolha dos nomes */
static inline s32 inicia_anim(Self *s, Obj *o)
{
    return FUN_001f4ba0(o, nome_por_modo(s->b.modo), nome_por_modo(s->b.modo), 1, 0x802, &s->f180, 0.02f);
}

static inline void bloco_init(Bloco *b, Self *self, Obj *o)
{
    FUN_001f7ac8(b, o, *o->mgr, D_003F8F74, D_003F8F78, 1,
                 (s32)power_value(&self->def->info, D_003D8E40, D_003A9DE8[(u8)get_character(self)]), 0x1555);
}

Self *SpellShockBowShot_construct(Self *self, s32 a1, s32 a2, s32 a3, Obj *obj, s32 a5)
{
    Spell_construct(self, a3, obj, a5, 1);
    self->f30 = 0;
    self->f34 = 0;
    self->vt = D_003BB040;
    self->f38 = 0;
    self->f3C = 0;
    bloco_init(&self->b, self, self->obj);
    self->f180 = 0;
    self->f34 = D_003F736C + inicia_anim(self, self->obj);
    self->f38 = FUN_00108660(self->f180, 3, 0.12f);
    self->b.f0C = 1.25f;
    self->b.f18 |= 2;
    FUN_001a43f8(lump_get_entry(*self->obj->mgr, D_003F8F7C, 1), self->obj, 1.0f);
    self->f18 = 1;
    return self;
}
