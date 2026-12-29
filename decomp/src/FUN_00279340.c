/* FUN_00279340: construtor de um ator derivado de FUN_00188550, com raio e velocidade aleatórios (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;           /* 0x00 */
    char pad04[0x38 - 0x04];
    V3 pos;               /* 0x38 */
    char pad44[0x60 - 0x44];
    char comp[0x90 - 0x60];
    s32 f90;              /* 0x90 */
    s32 f94;              /* 0x94 */
    char pad98[4];
    f32 f9C;              /* 0x9C */
    s32 fA0;              /* 0xA0 */
    s32 fA4;              /* 0xA4 */
    char padA8[4];
    V3 fAC;               /* 0xAC */
    f32 fB8;              /* 0xB8 */
    s32 fBC;              /* 0xBC */
    s32 fC0;              /* 0xC0 */
    s32 fC4;              /* 0xC4 */
    s32 fC8;              /* 0xC8 */
} Obj;

extern char D_003BE250[];
typedef struct {
    s32 n;
} World;
extern World D_003F7368;
extern s32 D_003FAA60;
asm(".extern D_003F7368, 4");

extern void GameObject_construct_00188550(Obj *self, void *name, V3 *pos, s32 a3);
extern void StandardModel_construct_002bf378(void *c);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void FUN_00258288(Obj *self);
extern void FUN_00181ce8(Obj *self);
extern f32 FUN_00166390(void);
extern void GameObject_v6(Obj *self, f32 v);
extern u32 FUN_00188c60(Obj *self);
extern f32 FUN_00188c88(Obj *self);
extern f32 FUN_00142c98(s32 id);
extern f32 FUN_00142d50(s32 id);
extern f32 FUN_001b5610(s32 world, V3 *pos, f32 radius);
extern void GameObject_v2(Obj *self, V3 *p);

static inline void v3_init(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 vary(Obj *self, f32 v) {
    return v * 400.0f * ((FUN_00188c88(self) - 0.5f) * 0.6f + 1.0f);
}

Obj *ExperienceProp_construct(Obj *self, BYREF_PARAM(V3, pos), s32 a2, s32 a3)
{ BYREF_LOCAL(V3, pos)
    V3 tmp;
    V3 off;
    u16 id;
    f32 h;

    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vtbl = D_003BE250;
    StandardModel_construct_002bf378(self->comp);
    v3_init(&self->fAC, 0.0f, 0.0f, 0.0f);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    FUN_00258288(self);
    FUN_00181ce8(self);
    self->f90 = 1;
    self->fA0 = 0x28;
    self->fA4 = (s32)(FUN_00166390() * (f32)a2);
    self->f94 = a3;
    GameObject_v6(self, 18.0f);
    self->fB8 = 300.0f;
    id = FUN_00188c60(self) % 65534U;
    self->fAC.x = vary(self, FUN_00142c98(id));
    self->fAC.y = vary(self, FUN_00142d50(id));
    self->fAC.z = 70.0f;
    h = FUN_001b5610(D_003F7368.n, &pos, 6.0f);
    if (D_003FAA60 & 0x400) {
        self->f9C = pos.z;
    } else if (__builtin_fabsf(h - pos.z) > 240.0f) {
        self->f9C = pos.z;
    } else {
        self->f9C = h;
    }
    v3_init(&off, 0.0f, 0.0f, 60.0f);
    {
        V3 *p = &self->pos;
        v3_init(&tmp, self->pos.x + off.x, p->y + off.y, p->z + off.z);
    }
    GameObject_v2(self, &tmp);
    if (self->f94) {
        self->fC0 = self->fBC = 0xFF;
    } else {
        self->fC0 = self->fBC = 0xFF;
    }
    self->fC8 = 0x258;
    self->fBC = self->fBC * 0.75f;
    self->fC0 = self->fC0 * 0.75f;
    self->fC4 = 0;
    return self;
}
