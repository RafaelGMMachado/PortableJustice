/* FUN_002a22c8: construtor de um efeito com 4 sub-efeitos nas quatro direcoes.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Self {
    void *vt;
    char pad4[0x34];
    V3 pos;        /* 0x38 */
    char pad44[0x14];
    s32 f58, f5C, f60;
    f32 f64, f68, f6C, f70;
    s32 f74, f78;
    void *part[4]; /* 0x7C */
} Self;

extern s8 D_003F9900[];
extern s8 D_003C2998[];
extern void *GameObject_construct_00188550(Self *self, const char *name, V3 *pos, s32 a3);
extern void FUN_00181ce8(Self *self);
extern s64 actor_get_flags(Self *self);
extern void FUN_00188fd0(Self *self, s64 flags);
extern void *FUN_0017c778(s32 size);
extern void *FUN_002a1bd8(void *mem, V3 *pos, V3 *dir, f32 a, f32 b);

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

Self *DarkseidFireTower_construct(Self *self, BYREF_PARAM(V3, pos), f32 a, f32 b, f32 c, f32 d) { BYREF_LOCAL(V3, pos)
    V3 p;
    V3 dir;
    void *mem;

    GameObject_construct_00188550(self, D_003F9900, &pos, 0);
    self->vt = D_003C2998;
    self->f64 = a;
    self->f58 = 0;
    self->f5C = 0;
    self->f68 = b;
    self->f60 = 0;
    self->f6C = c;
    self->f78 = (s32)(c * 60.0f);
    self->f74 = 0;
    self->f70 = d;
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    p = self->pos;
    p.z += 75.0f;
    mem = FUN_0017c778(0x48);
    v3set(&dir, 1.0f, 0.0f, 0.0f);
    self->part[0] = FUN_002a1bd8(mem, &p, &dir, 50.0f, 75.0f);
    mem = FUN_0017c778(0x48);
    v3set(&dir, -1.0f, 0.0f, 0.0f);
    self->part[1] = FUN_002a1bd8(mem, &p, &dir, 50.0f, 75.0f);
    mem = FUN_0017c778(0x48);
    v3set(&dir, 0.0f, 1.0f, 0.0f);
    self->part[2] = FUN_002a1bd8(mem, &p, &dir, 50.0f, 75.0f);
    mem = FUN_0017c778(0x48);
    v3set(&dir, 0.0f, -1.0f, 0.0f);
    self->part[3] = FUN_002a1bd8(mem, &p, &dir, 50.0f, 75.0f);
    return self;
}
