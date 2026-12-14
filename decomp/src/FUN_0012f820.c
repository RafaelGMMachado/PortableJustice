#include "../include/common.h"

asm(".extern D_003F7210, 4");

typedef struct {
    char pad000[0xAC];
    /* 0x0AC */ s8 fAC;
    char pad0AD[0x1B3];
    /* 0x260 */ void **bank;
    char pad264[0x178];
    /* 0x3DC */ s32 f3DC;
} Owner;

typedef struct {
    char pad000[8];
    /* 0x08 */ void *vtbl;
    /* 0x0C */ u8 flags;
    /* 0x10 */ s32 f10;
    /* 0x14 */ s32 f14;
    /* 0x18 */ void *h[3];
} Obj;

extern char D_003B3C60[];
extern const char *D_003A54A8[];
extern const char *D_003A54B8[];
extern struct { const char *p; } D_003F7210;

extern void FUN_0011b358(Obj *, Owner *);
extern void *FUN_00176f38(void *, const char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);

Obj *FUN_0012f820(Obj *self, Owner *owner)
{
    s32 i;

    FUN_0011b358(self, owner);
    self->f10 = 0;
    self->vtbl = D_003B3C60;
    self->flags = (self->flags | 1) & ~6;
    self->f14 = 0;
    for (i = 0; i < 3; i++) {
        self->h[i] = FUN_00176f38(*owner->bank, (!owner->f3DC ? D_003A54A8[i] : D_003A54B8[i]), 1);
    }
    self->f14 = owner->fAC;
    FUN_001a43f8(FUN_00176f38(*owner->bank, D_003F7210.p, 1), owner, 1.0f);
    return self;
}
