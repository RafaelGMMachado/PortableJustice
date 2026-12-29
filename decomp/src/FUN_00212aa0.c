/* FUN_00212aa0: construtor derivado de FUN_0019f2c8 (vtable D_003B98E0). */
#include "../include/function_names.h"
asm(".extern D_003F8BC8, 4");
asm(".extern D_003FB384, 4");
asm(".extern D_003F8BC0, 4");
asm(".extern D_003F8BD0, 4");
#include "../include/common.h"

/* Owner->shape: argumentos do construtor FUN_00196dc0. */
typedef struct {
    /* 0x00 */ s32 kind;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 w;
} Shape;

typedef struct {
    u8 pad0[0x48];
    /* 0x48 */ u8 kind;
} Info;

typedef struct {
    u8 pad0[0xA8];
    /* 0xA8 */ u8 anim[0x260 - 0xA8];
    /* 0x260 */ void **bank;
    u8 pad264[0x3DC - 0x264];
    /* 0x3DC */ s32 f3DC;
    u8 pad3E0[0x4A0 - 0x3E0];
    /* 0x4A0 */ Shape *shape;
} Owner;

typedef struct { u8 pad0[0x80]; } Body;
typedef struct { s32 a; s32 b; s32 c; } List3;

typedef struct {
    u8 pad0[0x08];
    /* 0x08 */ s32 level;
    /* 0x0C */ u8 *power;
    /* 0x10 */ Owner *owner;
    u8 pad14[0x18 - 0x14];
    /* 0x18 */ s32 state;
    u8 pad1C[0x2C - 0x1C];
    /* 0x2C */ void *vtbl;
    /* 0x30 */ s32 x30;
    /* 0x34 */ s32 x34;
    /* 0x38 */ s32 x38;
    /* 0x3C */ List3 list;
    u8 pad48[0x4C - 0x48];
    /* 0x4C */ s32 x4C;
    /* 0x50 */ s32 x50;
    u8 pad54[0x5C - 0x54];
    /* 0x5C */ s32 x5C;
    /* 0x60 */ Shape *savedShape;
    /* 0x64 */ Body b0;
    /* 0xE4 */ Body b1;
    /* 0x164 */ Body b2;
    /* 0x1E4 */ void *handle;
} Obj;

extern char D_003B98E0[];
extern char D_003F8978[];
extern char *D_003A9DE8[];
extern struct { s32 n; } D_003F7F60;
extern char *D_003F8BC8;
extern char *D_003F8BC0;
extern char *D_003F8BD0;

extern void *D_003FB380;
extern f32 D_003FB384;
extern f32 D_003FB388;

extern f32 FUN_0019f790(Obj *);
extern f32 FUN_0019f848(Obj *);
extern void Spell_construct(Obj *, s32, Owner *, u8 *, s32);
extern void FUN_00196dc0(Body *, s32, f32, f32, f32, f32);
extern void handle_set(void **, char *);
extern f32 FUN_001ac028(s32, s32, u8 *, char *, char *);
extern void FUN_00197080(Body *, f32);
extern void FUN_001975d8(Body *, f32, f32, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
extern void FUN_001977c8(Body *, f32);
extern void FUN_001a43f8(void *, Owner *, f32);

static inline void list_init(List3 *l)
{
    l->a = 0;
    l->b = 0;
    l->c = 0;
}

static inline s32 level_of(s32 r)
{
    return (D_003F7F60.n >= 1 && D_003F7F60.n <= 5) ? D_003F7F60.n : r;
}

static inline f32 stat_of(Info *info, char *name, s32 r)
{
    return FUN_001ac028(0, info->kind, (u8 *)info, name, D_003A9DE8[(u8)level_of(r)]);
}

Obj *SpellLassoSpin_construct(Obj *self, s32 a1, s32 a2, s32 level, Owner *owner, u8 *power)
{
    Spell_construct(self, level, owner, power, 1);
    self->vtbl = D_003B98E0;
    list_init(&self->list);
    self->x5C = -1;
    self->x4C = 0;
    self->x50 = 0;
    FUN_00196dc0(&self->b0, owner->shape->kind, owner->shape->x, owner->shape->y, owner->shape->z, owner->shape->w);
    FUN_00196dc0(&self->b1, 0x19, 50.0f, 0.0f, 250.0f, 0.0f);
    FUN_00196dc0(&self->b2, owner->shape->kind, owner->shape->x, owner->shape->y, owner->shape->z, owner->shape->w);
    self->handle = 0;
    handle_set(&self->handle, 0);
    {
        Owner *o = self->owner;

        self->savedShape = o->shape;
        o->shape = 0;
    }
    self->state = 3;
    FUN_00197080(&self->b0, stat_of((Info *)(self->power + 0x308), D_003F8978, self->level) * 12.0f + 12.0f);
    FUN_001975d8(&self->b0, 12.0f, 524272.0f, 0);
    {
        Owner *o = self->owner;
        void *snd = lump_get_entry(*o->bank, o->f3DC ? D_003F8BC8 : D_003F8BC0, 1);

        FUN_00106938(self->owner->anim, snd, 0x802, 0.2f, 0.2f);
        self->x34 = 0;
        self->x38 = (s32)((f32)FUN_001085f8(snd) * 3.0f * 0.25f);
    }
    self->x30 = 0;
    FUN_001977c8(&self->b1, 1.25f);
    FUN_001a43f8(lump_get_entry(*self->owner->bank, D_003F8BD0, 1), self->owner, 1.0f);
    D_003FB384 = FUN_0019f790(self);
    D_003FB388 = FUN_0019f848(self);
    asm(""); /* só ordem (C23): mantém o store de D_003FB388 antes do lw do argumento */
    handle_set(&D_003FB380, (char *)self->owner);
    return self;
}
