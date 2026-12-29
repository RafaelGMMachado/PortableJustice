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
extern void FUN_00259670(void *o, u32 bone, V3 *pos);
extern s16 FUN_00142d70(f32 y, f32 x);
extern u32 D_003F7278;
extern char D_006C7400[];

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

static inline s16 deg_to_ang(s32 deg) { return deg * 0xFFFF / 360; }

static inline f32 frand(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.0000152587890625f;
}

static inline f32 len_xy(V3 *t, V3 *v) {
    t->x = v->x;
    t->y = v->y;
    return sqrtf(t->x * t->x + t->y * t->y);
}

/* Comando de script: como FUN_00260670, com limites de desvio e dispersao (nomes sao hipoteses). */
s32 FUN_00260d30(void *ctx, s32 *args) {
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0) {
        V3 pos;
        V3 dir;
        union { V3 aim; Key key; } u;
        s32 extra;
        Obj *a = aimer(&h);

        v3_zero(&pos);
        v3_zero(&dir);
        if (args[4] & 1) {
            Obj *o;
            f32 c;

            FUN_00259670(FUN_00393d48(&h), args[3], &pos);
            o = FUN_00393d48(&h);
            c = FUN_00142c98(o->yaw);
            v3_set(&u.aim, c, FUN_00142d50(o->yaw), 0.0f);
            dir = u.aim;
        } else {
            FUN_00259790(FUN_00393d48(&h), args[3], &pos, &dir);
        }
        if (ref_ok(target_ref(a))) {
            V3 d;
            V3 va;
            V3 vb;
            V3 tmp;
            V3 off;
            V3 flat;
            s16 lim;
            s16 limz;
            s32 ang;
            s32 angz;
            s32 n;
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
            v3_norm(&tmp, &d);
            lim = deg_to_ang(args[5]);
            limz = deg_to_ang(args[6]);
            ang = FUN_00142d70(d.y, d.x);
            if (__builtin_abs(ang - FUN_00142d70(dir.y, dir.x)) < lim) {
                dir.x = d.x;
                dir.y = d.y;
            }
            angz = FUN_00142d70(d.z, len_xy(&tmp, &d));
            if (__builtin_abs(angz - FUN_00142d70(dir.z, len_xy(&flat, &dir))) < limz) dir.z = d.z;
            n = args[7];
            if (n > 0 && n < 90) {
                s16 spread = deg_to_ang(n);
                s16 r = (s32)((frand() - 0.5f) * (f32)spread);
                s16 to = FUN_00142d70(dir.y, dir.x) + r;

                dir.x = FUN_00142c98(to);
                dir.y = FUN_00142d50(to);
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

            FUN_00294ec8(mgr, h.p != 0 ? (Obj *)h.p : (Obj *)D_006C7400, &pos, &dir, type, extra);
        }
    }
    return 0;
}
