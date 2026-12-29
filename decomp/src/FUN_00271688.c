/* Desenha os ate 4 efeitos ligados ao objeto: presos aos ossos do modelo quando ele os tem, ou
 * nos pontos calculados a partir do angulo. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 m[9]; V3 pos; } Mat34;
typedef struct { f32 m[9]; } Mat33;
typedef struct { u8 pad0[0xC]; s32 bones; } Info;
typedef struct { Info *info; } Holder;

typedef struct Self {
    VEnt *vt;
    u8 pad4[0x170];
    f32 height;        /* 0x174 */
    u8 pad178[0x44];
    V3 pt[4];          /* 0x1BC */
    u8 pad1EC[0x18];
    void *model;       /* 0x204 */
    void *tex;         /* 0x208 */
    s32 active[4];     /* 0x20C */
} Self;

typedef void *(*PtrFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s32 (*AngFn)(void *);

extern void *lib_memset(void *dst, s32 c, u32 n);
extern void FUN_0017e9c8(s32 a);
extern void FUN_0017df58(void *self, void *h, s32 idx, Mat34 *out, f32 scale);
extern void FUN_00141618(Mat34 *out, Mat34 *a, Mat34 *b);
extern void gs_send_registers(void *model, void *tex, s32 a2, V3 *pos, Mat34 *m, void *color, s32 layer, s32 t3, s32 st);
extern void FUN_00142f98(Mat33 *m, s32 angle);
extern void FUN_001424a8(V3 *out, Mat33 *m, V3 *in);
extern void FUN_00143018(Mat34 *m, V3 *p, s16 angle);
extern void FUN_00141bf0(Mat34 *m, s32 a, s16 b);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((PtrFn)e->fn)((char *)o + e->delta);
}

static inline V3 *get_pos(Self *o) {
    VEnt *e = &o->vt[1];
    return ((PosFn)e->fn)((char *)o + e->delta);
}

static inline s32 get_angle(Self *o) {
    VEnt *e = &o->vt[3];
    return ((AngFn)e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) {
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void mat34_zero(Mat34 *m) {
    lib_memset(m, 0, sizeof(Mat34));
}

static inline void mat33_zero(Mat33 *m) {
    lib_memset(m, 0, sizeof(Mat33));
}

static inline s32 has_bones(Holder *h) {
    s32 r = 0;
    if (h->info != 0)
        r = h->info->bones != 0;
    return r;
}

void FUN_00271688(Self *self, Mat34 *base, s32 arg2) {
    Mat34 m;
    Mat34 bone;
    V3 v;
    s32 i;

    mat34_zero(&m);
    mat34_zero(&bone);
    if (has_bones(vcall(vcall(self, 38), 6))) {
        for (i = 0; i < 4; i++) {
            if (self->active[i] != 0) {
                if (arg2 != 0)
                    FUN_0017e9c8(arg2);
                FUN_0017df58(vcall(vcall(self, 39), 2), 0, i, &bone, 1.0f);
                FUN_00141618(&m, &bone, base);
                v3_set(&v, m.pos.x, m.pos.y, m.pos.z);
                gs_send_registers(self->model, self->tex, 4, &v, &m, 0, -1, 0, 0);
            }
        }
    } else {
        Mat33 rot;
        V3 pos;
        s32 j;

        v3_set(&v, 0.0f, 0.0f, 0.0f);
        j = 0;
        mat33_zero(&rot);
        FUN_00142f98(&rot, get_angle(self));
        for (; j < 4; j++) {
            if (self->active[j] != 0) {
                FUN_001424a8(&v, &rot, &self->pt[j]);
                v.z += self->height * 0.025641026f;
                {
                    V3 *p = get_pos(self);
                    V3 s;

                    v3_scale(&s, &v, 39.0f);
                    v3_add(&pos, p, &s);
                }
                FUN_00143018(&m, &pos, get_angle(self) + 0x4000);
                if (j < 2)
                    FUN_00141bf0(&m, 2, 0x7FFC);
                v3_set(&pos, m.pos.x, m.pos.y, m.pos.z);
                gs_send_registers(self->model, self->tex, 4, &pos, &m, 0, -1, 0, 0);
            }
        }
    }
    FUN_00172898();
    FUN_0017ea50();
}
