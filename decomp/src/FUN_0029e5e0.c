/* FUN_0029e5e0: construtor (base FUN_0029c218), irmao de FUN_0029e2f0; `selfPos` (achado pelo permuter) acerta os f4/f3. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    V3 r[4];
} Mat43;

typedef struct {
    char *vtbl;             /* 0x000 */
    char pad4[0x34];
    V3 pos;                 /* 0x038 */
    char pad44[0x104 - 0x44];
    Mat43 m;                /* 0x104 */
    char pad134[0x228 - 0x134];
    s32 f228;
    s32 f22c;
    char pad230[4];
    f32 f234;
    s32 f238;
    s32 f23c;
    s32 f240;
    u8 f244;
    u8 f245;
} Obj;

extern char D_003BFA88[];
extern void Prop_construct_0029c218(Obj *self, V3 *pos, s32 u3, s32 u4, TargetMask u5, s32 last);
extern void FUN_00397e50(void *p);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern V3 *FUN_00142640(V3 *out, Mat43 *m, V3 *in);
extern void GameObject_v2(Obj *self, V3 *pos);
extern void FUN_0029e7b0(Obj *self, s32 last);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

Obj *PhProp_construct_0029e5e0(Obj *self, BYREF_PARAM(V3, pos), f32 ang, Mat43 *m, s32 u3, s32 u4, s32 u5, s32 last) { BYREF_LOCAL(V3, pos)
    V3 d;
    V3 p;
    V3 *selfPos;

    Prop_construct_0029c218(self, &pos, u3, u4, u5, last);
    self->vtbl = D_003BFA88;
    FUN_00397e50((char *)self + 0x190);
    self->f234 = ang;
    self->f238 = 0;
    self->f23c = 0;
    self->f240 = 0;
    self->f244 = 0;
    self->f245 = 0xf0;
    FUN_00188fd0(self, actor_get_flags(self) | ((u64)0x8010 << 22));
    self->f22c = 0;
    self->f228 = -1;
    self->m = *m;
    self->m.r[3].x = 0.0f;
    self->m.r[3].y = 0.0f;
    self->m.r[3].z = 0.0f;
    v3_sub(&d, selfPos = &self->pos, &pos);
    FUN_00142640(&d, &self->m, &d);
    v3_add(&p, &pos, &d);
    GameObject_v2(self, &p);
    FUN_0029e7b0(self, last);
    return self;
}
