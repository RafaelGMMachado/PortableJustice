/* FUN_00251e78: construtor de SpellSuperPunch, derivado de FUN_0019f2c8 (vtable D_003BBC28).
   Inicia a animacao, o efeito e a duracao do golpe; devolve self. */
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

typedef struct SuperPunch {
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
    char p3C[0x40 - 0x3C];
    s32 fx;             /* +0x40 */
    s32 fx2;            /* +0x44 */
    s32 f48;
    void *anim;         /* +0x4C */
    s32 f50;
    f32 f54;
    f32 f58;
    s32 f5C;
} SuperPunch;

typedef struct Forced { s32 n; } Forced;

asm(".extern D_003F9134, 4");
asm(".extern D_003F912C, 4");
asm(".extern D_003F9138, 4");

extern char D_003BBC28[];
extern char D_003D8E80[];
extern char D_003D8E70[];
extern char *D_003A9DE8[];
extern Forced D_003F7F60;
typedef struct { char *p; } StrRef;
extern StrRef D_003F9134;
extern StrRef D_003F912C;
extern char *D_003F9138;

extern void Spell_construct(SuperPunch *, s32, Obj *, s32, s32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Obj *, f32);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(SuperPunch *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

SuperPunch *SpellSGSuperPunch_construct(SuperPunch *self, s32 a1, s32 a2, s32 a3, Obj *obj, s32 a5)
{
    void *anim;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = D_003BBC28;
    self->fx = -1;
    self->f48 = 0;
    self->f38 = 0;
    self->f34 = 0;
    anim = 0;
    FUN_001f4ba0(obj, D_003F9134.p, D_003F912C.p, 1, 0x803, &anim, 0.2f);
    self->anim = anim;
    self->f18 = 3;
    self->f30 = 0;
    self->fx2 = FUN_001a43f8(lump_get_entry(*self->obj->mgr, D_003F9138, 1), self->obj, 1.0f);
    self->f50 = 0;
    self->f54 = power_value(&self->def->info, D_003D8E80, D_003A9DE8[(u8)get_character(self)]);
    self->f58 = self->f54 / power_value(&self->def->info, D_003D8E70, D_003A9DE8[(u8)get_character(self)]) * (1.0f / 60.0f);
    self->f5C = 0;
    return self;
}
