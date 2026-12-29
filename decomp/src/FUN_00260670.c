#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; s16 yaw; char pad6[0x26]; char *name; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;

/* referencia ao alvo guardada no componente de mira */
typedef struct RefNode { s32 f0, f4, f8; void *fC; } RefNode;
typedef struct Ref { RefNode *p; } Ref;
extern Obj *handle_target(Ref *r);
extern f32 sqrtf(f32 x);
extern s32 lib_fixunssfsi(f32 x); /* float para inteiro sem sinal */
extern f32 FUN_00142c98(s32 ang);
extern f32 FUN_00142d50(s32 ang);
extern void FUN_00259790(void *o, u32 bone, V3 *pos, V3 *dir);
extern void *FUN_00294700(void);
extern char *FUN_00294ec8(void *self, Obj *o, V3 *pos, V3 *dir, s32 type, s32 extra);

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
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

static inline void handle_open(Handle *h, s32 id) {
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *aimer(Handle *h) { return vget(vget(vget(FUN_00393d48(h), 36), 9), 6); }
static inline Ref *target_ref(Obj *a) { return (Ref *)vget(a, 6); }

static inline s32 ref_ok(Ref *r) {
    RefNode *n = r->p;
    s32 ok = 0;

    if (n != 0) ok = n->fC != 0;
    return ok;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x) {
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v) {
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *out = *v;
}

typedef struct { s32 a, b; } __attribute__((aligned(16))) Key;
extern Obj *D_003F7540;
extern void gads_manager_create(void);
extern Key *string_key_make(Key *out, char *name);

static inline Obj *datamgr(void) {
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

extern char D_003E1EF0[];

static inline f32 shot_speed(Handle *h) { return vgetf(vget(vget(FUN_00393d48(h), 36), 13), 17); }

static inline void vvel(V3 *out, Obj *o) {
    VEnt *e = &o->vt[15];
    ((void (*)(V3 *, void *))e->f)(out, (char *)o + e->d);
}

static inline f32 dist2d(V3 *a, V3 *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

/* Comando de script: dispara a arma args[2] do osso args[3], mirando a frente do alvo (nomes sao hipoteses). */
s32 FUN_00260670(void *ctx, s32 *args) {
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        V3 pos;
        V3 dir;
        union { V3 aim; Key key; } u;
        s32 extra;

        v3_zero(&pos);
        v3_zero(&dir);
        FUN_00259790(FUN_00393d48(&h), args[3], &pos, &dir);
        if (ref_ok(target_ref(aimer(&h)))) {
            V3 d;
            V3 va;
            V3 vb;
            V3 tmp;
            V3 off;
            Obj *t = handle_target(target_ref(aimer(&h)));

            u.aim = *vpos(t);
            if (shot_speed(&h) != 0.0f) {
                f32 k;
                V3 *out;

                out = &va;
                vvel(out, vget(t, 41));
                out = &vb;
                vvel(out, vget(t, 41));
                v3_set(&d, va.x, vb.y, 0.0f);
                {
                    V3 *p = vpos(FUN_00393d48(&h));
                    k = dist2d(p, vpos(t));
                }
                k /= shot_speed(&h);
                v3_mul(&va, &d, k);
                u.aim.x += va.x;
                u.aim.y += va.y;
                u.aim.z += va.z;
            }
            v3_set(&off, 0.0f, 0.0f, vgetf(t, 7) * 0.6f);
            v3_add(&tmp, &u.aim, &off);
            v3_sub(&d, &tmp, &pos);
            switch (args[2]) {
            case 2:
            case 3: {
                Obj *o = FUN_00393d48(&h);
                f32 c = FUN_00142c98(o->yaw);

                v3_set(&tmp, c, FUN_00142d50(o->yaw), 0.0f);
                d = tmp;
                break;
            }
            }
            v3_norm(&tmp, &d);
            v3_norm(&tmp, &dir);
            {
                f32 x = d.x - dir.x;
                f32 y = d.y - dir.y;
                f32 z = d.z - dir.z;

                if (x * x + y * y + z * z < 0.5f) dir = d;
            }
        }
        {
            Obj *m = datamgr();
            VEnt *e = &m->vt[24];
            char *self = (char *)m + e->d;
            Key *key = &u.key;

            string_key_make(key, D_003E1EF0);
            extra = ((s32 (*)(void *, Key *, s32))e->f)(self, key, args[2]);
        }
        {
            s32 type = args[2];
            void *mgr = FUN_00294700();

            FUN_00294ec8(mgr, FUN_00393d48(&h), &pos, &dir, type, extra);
        }
    }
    return 0;
}
