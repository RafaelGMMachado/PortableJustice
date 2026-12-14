#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad0[0x30];
} Text;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Trio;

typedef struct {
    /* 0x000 */ void *vtbl;
    char pad004[0x224];
    /* 0x228 */ Text t0;
    /* 0x258 */ Text t1;
    /* 0x288 */ Text t2;
    /* 0x2B8 */ s32 f2B8;
    /* 0x2BC */ s32 f2BC;
    /* 0x2C0 */ s32 f2C0;
    /* 0x2C4 */ Trio trio0;
    /* 0x2D0 */ Trio trio1;
} Obj;

extern char D_003BCF48[];
extern char D_003E3738[];
extern char D_003E3748[];
extern char D_003E3758[];
extern char D_003E3768[];
extern char D_003E3778[];
extern char D_003E3788[];
extern char D_003E3798[];

extern void FUN_0026f910(Obj *, s32, Vec3 *, s16);
extern void FUN_002bf378(Text *);
extern void FUN_002bf440(Text *, void *);
extern void FUN_002bf488(Text *, void *);
extern void *FUN_00176f38(char *group, char *name, s32 warn);

static inline void trio_init(Trio *t)
{
    t->a = 0;
    t->b = 0;
    t->c = 0;
}

Obj *FUN_00271c70(Obj *self, s32 a, Vec3 pos, s16 kind)
{
    FUN_0026f910(self, a, &pos, kind);
    self->vtbl = D_003BCF48;
    FUN_002bf378(&self->t0);
    FUN_002bf378(&self->t1);
    FUN_002bf378(&self->t2);
    trio_init(&self->trio0);
    trio_init(&self->trio1);
    FUN_002bf440(&self->t0, FUN_00176f38(D_003E3738, D_003E3748, 1));
    FUN_002bf488(&self->t0, FUN_00176f38(D_003E3738, D_003E3758, 1));
    FUN_002bf440(&self->t1, FUN_00176f38(D_003E3738, D_003E3768, 1));
    FUN_002bf488(&self->t1, FUN_00176f38(D_003E3738, D_003E3778, 1));
    FUN_002bf440(&self->t2, FUN_00176f38(D_003E3738, D_003E3788, 1));
    FUN_002bf488(&self->t2, FUN_00176f38(D_003E3738, D_003E3798, 1));
    self->f2B8 = 0x32;
    self->f2BC = 0x19;
    self->f2C0 = 0;
    return self;
}
