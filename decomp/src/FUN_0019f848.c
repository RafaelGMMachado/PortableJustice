typedef signed char s8; typedef unsigned char u8;
typedef int s32; typedef float f32;

typedef struct { u8 pad0[0x48]; u8 kind; } Info;
typedef struct { u8 pad0[0x308]; Info info; u8 pad351[0x358 - 0x351]; f32 bonus; } Hero;
typedef struct { u8 pad0[0x368]; s32 team; } Owner;
typedef struct { u8 pad0[8]; s32 level; Hero *hero; Owner *owner; } Self;
typedef struct { u8 pad0[4]; s8 count; u8 pad5[0xB8 - 5]; } Team;

extern Team D_006C2D60[];
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003F8998[];

f32 FUN_001ac028(s32, s32, Info *, char *, s32);
s32 FUN_001ac400(s32, Info *, char *, s32);

static inline s32 level(s32 r) {
    s32 v = r;
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5) v = D_003F7F60;
    return v;
}

f32 FUN_0019f848(Self *self) {
    Hero *h = self->hero;
    Info *info = &h->info;
    s32 *name = &D_003A9DE8[(u8)level(self->level)];
    f32 v = FUN_001ac028(0, info->kind, info, D_003F8998, *name);

    if (FUN_001ac400(info->kind, info, D_003F8998, *name) != 0) {
        v *= 3.0f;
    }
    return v + v * ((f32)((D_006C2D60 + self->owner->team)->count - 1) * self->hero->bonus);
}
