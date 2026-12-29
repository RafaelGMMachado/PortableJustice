#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;

extern void FUN_0017e2c0(void *model, V3 *pos, s32 yaw, void *pose, u32 bone, V3 *out, V3 *dir, f32 scale);
extern void particle_add(void *emitter, V3 *pos, V3 *vel, f32 t);
extern char D_006C7458[];

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vgetf(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Comando de script: solta particulas no osso args[2] do ator (nomes sao hipoteses). */
s32 FUN_002618b0(void *ctx, s32 *args) {
    Handle h;
    V3 out;
    V3 pos;
    Obj *model;
    Obj *pose;
    s32 yaw;
    V3 *pp;
    V3 *pv;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        v3_zero(&out);
        model = vget(vget(FUN_00393d48(&h), 39), 2);
        pos = *vpos(FUN_00393d48(&h));
        pp = &pos;
        yaw = vint(FUN_00393d48(&h), 3);
        pose = vget(vget(vget(FUN_00393d48(&h), 36), 8), 11);
        pv = &out;
        FUN_0017e2c0(model, pp, yaw, pose, args[2], pv, 0, vgetf(FUN_00393d48(&h), 15));
        v3_zero(&pos);
        particle_add(D_006C7458, pv, pp, 0.1f);
    }
    return 0;
}
