#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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
/* ordem dos argumentos deduzida do codigo gerado; difere da definicao em FUN_00259378.c (ver FUN_00259e60.c) */
#ifdef __mips__
extern s32 FUN_00259378(void *self, V3 pos, f32 minDist, f32 maxDist, s32 angle, s16 cone);
#else
extern s32 FUN_00259378(void *self, BYREF(V3) pos, s32 angle, s16 cone, f32 minDist, f32 maxDist);
#endif
extern void debug_print(s32 level, char *fmt, ...);
#ifdef __mips__
extern s32 FUN_00163408(void *t, void *self, f32 lo, f32 hi, u32 flags, s32 a, f32 *b, s32 *c, V3 *d);
#else
extern s32 FUN_00163408(f32 lo, f32 hi, void *t, void *self, u32 flags, s32 a, f32 *b, s32 *c, V3 *d);
#endif
extern void FUN_001ade60(V3 *at, void *a, void *b, s32 c, f32 k);
extern s64 actor_get_flags(void *o);
extern char D_003E1F10[];
extern char D_003E1F40[];
extern char D_003E1F50[];
extern char D_003E1F60[];
extern char D_003F9248[];
extern char D_006C7400[];

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vgetf(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline s32 vint(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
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

static inline f32 fmax_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}


typedef struct { s32 a, b; } __attribute__((aligned(16))) Key;
extern Obj *D_003F7540;
extern void gads_manager_create(void);
extern Key *string_key_make(Key *out, char *name);

static inline Obj *datamgr(void) {
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

static inline char *handle_name(Handle *h) { return h->p != 0 ? FUN_00393d48(h)->name : D_003F9248; }
static inline Obj *handle_get(Handle *h) { return h->p != 0 ? (Obj *)h->p : (Obj *)D_006C7400; }
static inline Obj *handle_obj(Handle *h) {
    Obj *p;

    if (h->p != 0) p = h->p;
    else p = (Obj *)D_006C7400;
    return p;
}

static inline s32 query(char *table, char *row, char *col) {
    Obj *m = datamgr();
    VEnt *e = &m->vt[11];
    char *self = (char *)m + e->d;
    Key a;
    Key b;
    Key c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Key *, Key *, Key *))e->f)(self, &a, &b, &c);
}

/* Comando de script: golpe do ator no seu alvo, se estiver no arco (nomes sao hipoteses). */
s32 FUN_00261c08(void *ctx, s32 *args) {
    Handle h;

    handle_open(&h, args[1]);
    if (h.p != 0 && ref_ok(target_ref(aimer(&h)))) {
        V3 at;
        V3 off;
        V3 *p;
        V3 *pat;
        f32 dmg;
        f32 len;
        f32 near;
        f32 far;
        s32 bits;
        u32 flags;
        s16 cone;
        Obj *t;
        Obj *foe;
        s32 lo, size, hi;
        s32 lo2, arc, hi2;

        p = vpos(FUN_00393d48(&h));
        v3_set(&off, 0.0f, 0.0f, vgetf(FUN_00393d48(&h), 7) * 0.5f);
        v3_add(&at, p, &off);
        dmg = fmax_s(0.0f, (f32)args[2]);
        bits = args[3];
        flags = (bits & 1) << 26;
        if (bits & 2) flags |= 0x08000000;
        if (bits & 4) flags |= 0x10000000;
        if (bits & 8) flags |= 0x20000000;
        if (bits & 16) flags |= 0x40000000;
        lo = 0;
        size = args[4];
        hi = 100;
        len = (f32)*imin(&hi, imax(&lo, &size)) * 12.0f;
        lo2 = 0;
        arc = args[5];
        hi2 = 360;
        cone = (s16)((f32)*imin(&hi2, imax(&lo2, &arc)) * 65535.0f / 360.0f * 0.5f);
        foe = handle_target(target_ref(aimer(&h)));
        pat = &at;
        near = vgetf(FUN_00393d48(&h), 5);
        far = vgetf(FUN_00393d48(&h), 5) + len;
#ifdef __mips__
        if (FUN_00259378(foe, *pat, near, far, vint(FUN_00393d48(&h), 3), cone)) {
#else
        if (FUN_00259378(foe, BYREF_ARG(*pat), vint(FUN_00393d48(&h), 3), cone, near, far)) {
#endif
            Obj *self;
            f32 v;

            {
                char *fmt = D_003E1F10;
                char *nm = handle_name(&h);
                Obj *o = handle_obj(&h);

                debug_print(0x80000000, fmt, nm, o, handle_target(target_ref(aimer(&h)))->name);
            }
            v = (f32)query(D_003E1F40, FUN_00393d48(&h)->name, D_003E1F50);
            if (v > 0.0f) dmg = v;
            if (!(actor_get_flags(handle_target(target_ref(aimer(&h)))) & ((s64)0xF000 << 21))) dmg = 200.0f;
            t = handle_target(target_ref(aimer(&h)));
            if (h.p != 0) self = h.p;
            else self = (Obj *)D_006C7400;
#ifdef __mips__
            FUN_00163408(t, self, dmg, dmg, flags, 0, 0, 0, 0);
#else
            FUN_00163408(dmg, dmg, t, self, flags, 0, 0, 0, 0);
#endif
            if (args[3] & 0x20) {
                V3 half;
                V3 d;
                V3 *a = vpos(self);
                V3 *b = vpos(self);

                v3_sub(&d, b, vpos(t));
                v3_mul(&half, &d, 0.5f);
                v3_add(&off, a, &half);
                off.z += vgetf(self, 7) * 0.75f;
                FUN_001ade60(&off, self, t, 0, 12.0f);
            }
        } else {
            char *fmt = D_003E1F60;
            char *nm = handle_name(&h);

            debug_print(0x80000000, fmt, nm, handle_get(&h));
        }
    }
    return 0;
}
