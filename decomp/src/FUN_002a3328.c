/* FUN_002a3328: construtor derivado de FUN_00188550 (posicao por valor) com componente em +0x58; ajusta flags e a altura z. */
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    VE *vtbl;
} Comp;

typedef struct {
    void *vtbl;      /* 0x00 */
    char pad4[0x54];
    Comp comp;       /* 0x58 */
    char pad5C[0x88 - 0x5C];
    V3 home;         /* 0x88 */
    f32 f94;         /* 0x94 */
    s32 f98;         /* 0x98 */
    s32 f9C;         /* 0x9C */
} Obj;

typedef u8 (*GetFn)(void *);
typedef void (*SetFn)(void *, u8);

extern Obj *FUN_00188550(Obj *self, void *name, V3 pos, s32 a3);
extern void FUN_002bf378(Comp *c);
extern void FUN_00258288(Obj *self);
extern void FUN_00181ce8(Obj *self);
extern s64 FUN_00188fc8(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern f32 FUN_001b5610(s32 world, f32 radius, V3 *pos);
extern char D_003C2B30[];
extern char D_003C26B0[];
extern s32 D_003F7368;
extern s32 D_003FAA60;

static inline void base_ctor(Obj *self, Comp *c, void *name, V3 pos, s32 a3) {
    FUN_00188550(self, name, pos, a3);
    self->vtbl = D_003C2B30;
    FUN_002bf378(c);
    FUN_00258288(self);
}

Obj *FUN_002a3328(Obj *self, void *name, V3 pos, s32 a3) {
    VE *e;
    char *t;
    f32 h;
    f32 z;
    Comp *c = &self->comp;

    base_ctor(self, c, name, pos, a3);
    self->vtbl = D_003C26B0;
    self->home = pos;
    self->f94 = 250.0f;
    self->f98 = 1;
    self->f9C = 0;
    FUN_00181ce8(self);
    e = &c->vtbl[15];
    t = (char *)c + e->d;
    ((SetFn)e->f)(t, ((GetFn)c->vtbl[14].f)((char *)c + c->vtbl[14].d) | 1);
    FUN_00188fd0(self, FUN_00188fc8(self) | ((s64)0x8000 << 22));
    h = FUN_001b5610(D_003F7368, 6.0f, &pos);
    if (D_003FAA60 & 0x400) {
        self->home.z = pos.z + 24.0f;
    } else if (__builtin_fabsf(h - pos.z) > 240.0f) {
        self->home.z = pos.z + 36.0f;
    } else {
        self->home.z = h + 36.0f;
    }
    return self;
}
