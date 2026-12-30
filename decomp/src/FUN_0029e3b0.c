/* FUN_0029e3b0: construtor (base FUN_0029c218), irmao de FUN_0029e5e0: matriz girada em type+0x4000 (hipotese). */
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

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct {
    char *vtbl;             /* 0x000 */
    char pad4[0x34];
    V3 pos;                 /* 0x038 */
    char pad44[0x104 - 0x44];
    Mat43 m;                /* 0x104 */
    char pad134[4];
    VEnt *vt138;            /* 0x138 */
    char pad13c[0x228 - 0x13C];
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
extern void Prop_construct_0029c218(Obj *self, V3 *pos, void *u3, s32 u4, TargetMask u5, s32 last);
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


extern short FUN_0017d818(void *, s32);
extern void FUN_00107ef8(s32, s32, Mat43 *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_001430c8(Mat43 *, V3 *, s16, f32);
extern void FUN_00141618(Mat43 *, Mat43 *, Mat43 *);

typedef u64 (*BitsFn)(void *);

static inline void clear_mtx(Mat43 *m) {
    lib_memset(m, 0, sizeof(Mat43));
}

static inline void rot_mtx(Obj *self, s16 type) {
    Mat43 mat;
    V3 zero;

    clear_mtx(&mat);
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    FUN_001430c8(&mat, &zero, (s16) (type + 0x4000), self->f234);
    FUN_00141618(&self->m, &self->m, &mat);
}

typedef struct {
    VEnt *vt;
} Sub;

static inline u64 sub_bits(Sub *o) {
    return ((BitsFn)o->vt[6].fn)((char *)o + o->vt[6].delta);
}

Obj *PhProp_construct_0029e3b0(Obj *self, BYREF_PARAM(V3, pos), s16 type, void *tbl, s32 u4, TargetMask u5, s32 last, f32 ang) { BYREF_LOCAL(V3, pos)
    u64 bits;
    union {
        struct {
            Mat43 mat;
            V3 zero;
        } r;
        struct {
            V3 d;
            s32 pad;
            V3 p;
        } v;
    } u;

    Prop_construct_0029c218(self, &pos, tbl, u4, u5, last);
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
    bits = sub_bits((Sub *)&self->vt138);
    if (bits) {
        s32 n = self->f228;

        do {
            bits >>= 1;
            n++;
        } while (bits);
        self->f228 = n;
    }
    FUN_00107ef8(0, FUN_0017d818(tbl, self->f228), &self->m);
    clear_mtx(&u.r.mat);
    u.r.zero.x = 0.0f;
    u.r.zero.y = 0.0f;
    u.r.zero.z = 0.0f;
    FUN_001430c8(&u.r.mat, &u.r.zero, (s16) (type + 0x4000), self->f234);
    FUN_00141618(&self->m, &self->m, &u.r.mat);
    v3_sub(&u.v.d, &self->pos, &pos);
    FUN_00142640(&u.v.d, &self->m, &u.v.d);
    v3_add(&u.v.p, &pos, &u.v.d);
    GameObject_v2(self, &u.v.p);
    FUN_0029e7b0(self, last);
    return self;
}
