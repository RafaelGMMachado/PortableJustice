/* FUN_00158e40: construtor de GlowingShaft (base FUN_00188550). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

/* GlowingShaft: facho de luz que gira. */
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0xC];
    u8 f10;             /* 0x10 */
    char p11[0x47];
    s32 left;           /* 0x58: quadros que faltam */
    s32 total;          /* 0x5C */
    s16 r, g, b, a;     /* 0x60 */
    void *model;        /* 0x68 */
    void *tex;          /* 0x6C */
} Self;

extern VE D_003B5AE8[];
extern void GameObject_construct_00188550(Self *, void *, V3 *, s32);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_00181ce8(Self *);
extern void *lump_get_entry(char *, char *, s32);

Self *GlowingShaft_construct(Self *self, BYREF_PARAM(V3, pos), s32 time, s32 r, s32 g, s32 b, u8 a, char *model, char *file, char *tex,
                   char *texFile)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vt = D_003B5AE8;
    self->left = time;
    self->total = time;
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = (s32)(a * 0.75f + 0.5f);
    FUN_00188fd0(self, actor_get_flags(self) | 0x24800200);
    FUN_00181ce8(self);
    self->model = lump_get_entry(file, model, 1);
    self->tex = lump_get_entry(texFile ? texFile : file, tex, 1);
    self->f10 = 0x30;
    return self;
}
