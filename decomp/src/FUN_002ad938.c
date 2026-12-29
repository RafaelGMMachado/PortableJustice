/* Construtor de objeto de cenario com propriedades lidas do mapa e fase aleatoria (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    const void *vtbl;
    char pad4[0x55];
    u8 f59;
    u8 f5A;
    u8 f5B;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
} Self;

extern char D_003C1498[];
extern char D_003A9F00[];
extern char D_003E5908[];
extern char D_003F9978[];
extern char D_003F9980[];
extern char D_003F9988[];
extern char D_003F9990[];
extern struct { u32 seed; } D_003F727C;

extern void GameObject_construct_00188550(Self *, s32, BYREF(V3), void *);
extern s32 lump_get(char *);
extern void GameObject_v6(Self *, f32);
extern void GameObject_v4(Self *, s32);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_00181ce8(Self *);
extern char *FUN_001889d8(Self *, const char *, s32);
extern s32 FUN_00188b10(Self *, const char *, s32);

Self *MeteorSpawner_construct(Self *self, s32 kind, s16 type, BYREF_PARAM(V3, pos), void *env)
{ BYREF_LOCAL(V3, pos)
    s32 r;

    GameObject_construct_00188550(self, kind, BYREF_ARG(pos), env);
    self->vtbl = D_003C1498;
    self->f59 = 0;
    lump_get(D_003A9F00);
    GameObject_v6(self, 60.0f);
    GameObject_v4(self, type);
    FUN_00188fd0(self, actor_get_flags(self) | 0x04000200);
    FUN_00181ce8(self);
    if (FUN_001889d8(self, D_003E5908, 0))
        self->f5C = FUN_00188b10(self, D_003E5908, 0) * 60;
    else
        self->f5C = 240;
    if (FUN_001889d8(self, D_003F9978, 0))
        self->f5A = FUN_00188b10(self, D_003F9978, 0);
    else
        self->f5A = 1;
    if (FUN_001889d8(self, D_003F9980, 0))
        self->f5B = FUN_00188b10(self, D_003F9980, 0);
    else
        self->f5B = 1;
    if (FUN_001889d8(self, D_003F9988, 0))
        self->f64 = FUN_00188b10(self, D_003F9988, 0) != 0;
    else
        self->f64 = 0;
    if (FUN_001889d8(self, D_003F9990, 0))
        self->f68 = FUN_00188b10(self, D_003F9990, 0) != 0;
    else
        self->f68 = 0;
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    r = D_003F727C.seed >> 16;
    self->f60 = r % self->f5C;
    return self;
}
