/* FUN_002a4660: construtor derivado de FUN_002a3e80, com quatro faixas de animacao sorteadas.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    void *vtbl;             /* 0x000 */
    char p4[0x1C];
    char link[0x154];       /* 0x020 */
    s32 x174;               /* 0x174 */
    s32 x178;
    s32 x17C;
    Handle h180;            /* 0x180 */
    Handle h184;
    Handle h188;
    s32 x18C;
    s32 x190;
    s32 x194, x198, x19C, x1A0, x1A4;
    s32 x1A8;
    s32 x1AC, x1B0, x1B4;
    V3 v1B8;                /* 0x1B8 */
    V3 v1C4;                /* 0x1C4 */
} Obj;

extern void SimpleAnimatedObject_construct_002a3e80(Obj *self, char *name, BYREF(V3) pos, s32 a);
extern void handle_set(Handle *h, void *p);
extern void FUN_00174bc8(void *list, void *link, Obj *self);
extern void FUN_001296e8(Obj *self, s32 first, s32 last, s32 cur, s32 step);
extern void FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern void FUN_00121e00(Obj *self);
extern void GameObject_v20(Obj *self, s32 v);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern char D_003C23C0[];
extern char D_003FBB38[8];
extern struct { u32 seed; } D_003F7278;

static inline void handle_init(Handle *h) {
    h->p = 0;
    handle_set(h, 0);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline s32 rnd(s32 n) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278.seed >> 16) % n;
}

Obj *TeleportingColumn_construct(Obj *self, char *name, BYREF_PARAM(V3, pos), s32 a3) { BYREF_LOCAL(V3, pos)
    s32 a, b, c, d;

    SimpleAnimatedObject_construct_002a3e80(self, name, BYREF_ARG(pos), a3);
    self->vtbl = D_003C23C0;
    handle_init(&self->h180);
    handle_init(&self->h184);
    handle_init(&self->h188);
    self->x18C = 0;
    self->x190 = 0;
    v3_zero(&self->v1B8);
    v3_zero(&self->v1C4);
    FUN_00174bc8(D_003FBB38, self->link, self);
    self->x174 = 0;
    self->x1A4 = 0;
    self->x1A0 = 0;
    self->x19C = 0;
    self->x198 = 0;
    self->x194 = 0;
    self->x1AC = 0;
    self->x1B4 = 0;
    self->x1B0 = 0;
    a = rnd(5);
    b = rnd(7) + 6;
    c = rnd(8) + 14;
    d = rnd(7) + 23;
    FUN_001296e8(self, 0, 5, a, 2);
    FUN_001296e8(self, 6, 13, b, 2);
    FUN_001296e8(self, 14, 22, c, 2);
    FUN_001296e8(self, 23, 31, d, 2);
    FUN_0013bc30(self, 1, 1, 1);
    FUN_00121e00(self);
    GameObject_v20(self, 2);
    self->x178 = 0;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x9000 << 24));
    return self;
}
