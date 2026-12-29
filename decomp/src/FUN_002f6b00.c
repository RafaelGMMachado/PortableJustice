/* Construtor de um objeto voador (hipotese): monta a base e os sub-objetos e o posiciona em volta da camera. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct V2 {
    f32 x, y;
} V2;

typedef struct Mat33 {
    f32 m[3][3];
} Mat33;

typedef struct Slot {
    void *ref;            /* 0x00 */
    s32 f04;
    f32 f08;
    s32 f0C;
    f32 f10;
    s32 f14;
    s32 f18;
    s16 f1C;
    s16 f1E;
} Slot;

typedef struct Slots {
    s32 x0;               /* 0x00 */
    s8 count;             /* 0x04 */
    s8 max;               /* 0x05 */
    s16 flags;
    Slot s[1];            /* 0x08 */
} Slots;

typedef struct Part {
    char *vt;             /* 0x00 */
    f32 f04;
    s16 f08;
    s16 f0A;
    s32 f0C;
    u64 f10;
    f32 f18;
    s32 f1C;
} Part;

typedef struct Obj {
    char *vt;             /* 0x00 */
    char p004[4];
    f32 f08;              /* 0x08 */
    char p00C[0x50];
    s32 f5C;              /* 0x5C */
    s32 f60;              /* 0x60 */
    V3 f64;               /* 0x64 */
    s32 f70;
    s32 f74;
    s32 f78;
    V3 f7C;
    char p088[0xC];
    V3 f94;
    V3 fA0;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    void *fB8;
    void *fBC;
    void *fC0;
    char p0C4[4];
    char fC8[0x30];       /* 0xC8 */
    char fF8[0xC];        /* 0xF8 */
    char f104[0x2DC];     /* 0x104 */
    Slots slots;          /* 0x3E0 */
    Part part;            /* 0x408 */
} Obj;

extern char D_003C4ED0[];
extern char D_003BC860[];
extern char D_003F9C48[];
extern char D_003E8D20[];
extern char D_003E8E48[];
extern char D_003E8E58[];
extern char D_003E8E68[];
extern char D_003E8E78[];
extern char D_003E8E88[];
extern V3 D_006BC8F0;
extern V3 D_006BC900;
typedef struct Count { s32 n; } Count;
extern Count D_003FBD3C;
extern f32 D_003FBD38;
typedef struct Seed { u32 s; } Seed;
extern Seed D_003F7278;

extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */
extern void GameObject_construct_00188550(Obj *o, void *name, BYREF(V3) pos, s32 a);
extern void StandardModel_construct_002bf378(void *p);
extern void StandardEffects_construct_002bf958(void *p);
extern void StandardBehavior_construct(void *p, Obj *o);
extern Part *ICreature_construct_003941f0(Part *p);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern void StandardModel_v3(void *p, void *a);
extern void StandardModel_v5(void *p, void *a);
extern void FUN_00181ce8(Obj *o);
extern void GameObject_v16(Obj *o, f32 v);
extern void FUN_00106570(Slots *s);
extern s32 StandardModel_v2(void *p);
extern void FUN_00187bd8(Obj *o, s32 v);
extern void GameObject_v6(Obj *o, f32 v);
extern s64 actor_get_flags(Obj *o);
extern void FUN_00188fd0(Obj *o, s64 flags);
extern void FUN_00121e00(Obj *o);
extern s32 FUN_00188c60(Obj *o);
extern f32 FUN_00142c98(s32 angle); /* seno */
extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern void GameObject_v2(Obj *o, V3 *pos);
extern f32 FUN_00188c88(Obj *o);
extern short FUN_00142d70(f32 y, f32 x);
extern void GameObject_v4(Obj *o, s32 angle);
extern void *lib_memset(void *p, s32 v, u32 n);
extern void FUN_00140f80(Mat33 *m);
extern void FUN_001417d8(Mat33 *m, s32 axis, s16 angle);
extern void FUN_001424a8(V3 *out, Mat33 *m, V3 *in);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_copy(V3 *r, const V3 *a)
{
    *r = *a;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_cross(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static inline void v3_cross_direct(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline void mat_clear(Mat33 *m)
{
    lib_memset(m, 0, 0x24);
}

static inline f32 rsqrt_approx(f32 v)
{
    union {
        f32 f;
        u32 i;
    } u;
    s32 k;

    u.f = v;
    k = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    u.i = k;
    return u.f;
}

static inline f32 v3_len2(const V3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void v3_norm(V3 *v)
{
    f32 k = rsqrt_approx(v3_len2(v));

    v->x *= k;
    v->y *= k;
    v->z *= k;
}

Obj *boss_Bee_construct(Obj *self)
{
    V3 zero;      /* 0x00 */
    V3 d;         /* 0x10 */
    V3 fwd;       /* 0x20 */
    V3 right;     /* 0x30 */
    V3 up;        /* 0x40 */
    V3 tr;        /* 0x50 */
    V3 tc;        /* 0x60 */
    V3 hit;       /* 0x70 */
    V3 h;         /* 0x80 */
    V3 t90;       /* 0x90 */
    V3 tA0;       /* 0xA0 */
    V3 tB0;       /* 0xB0 */
    V3 off;       /* 0xC0 */
    V2 flat;      /* 0xD0 */
    Mat33 m;      /* 0xE0 */
    V3 rot;       /* 0x110 */
    f32 sn;
    f32 cs;
    f32 k;
    f32 len;
    f32 dist;
    s32 angle;
    s32 yaw;
    f32 ratio;
    f32 reach;
    f32 spread;
    f32 rim;
    V3 *goal = &self->f64;
    void *snd = self->fC8;
    Slots *sl = &self->slots;
    Part *pt;

    v3_zero(&zero);
    GameObject_construct_00188550(self, D_003F9C48, BYREF_ARG(zero), 0);
    self->vt = D_003C4ED0;
    self->f5C = 0;
    v3_zero(goal);
    v3_zero(&self->f7C);
    v3_zero(&self->f94);
    v3_zero(&self->fA0);
    self->fAC = 0;
    self->fB0 = 0;
    StandardModel_construct_002bf378(snd);
    StandardEffects_construct_002bf958(self->fF8);
    StandardBehavior_construct(self->f104, self);
    sl->x0 = 0;
    {
        Slot *s = sl->s;
        s32 i;

        for (i = 0; i != -1; i--, s++) {
            s->ref = 0;
            s->f04 = 0;
            s->f1C = 0;
        }
    }
    pt = &self->part;
    sl->max = 1;
    ICreature_construct_003941f0(pt);
    self->part.vt = D_003BC860;
    pt->f04 = 8.0f;
    pt->f08 = 0;
    pt->f10 = 0;
    pt->f18 = 0.0f;
    pt->f1C = 0;
    D_003FBD3C.n++;
    reach = 96.0f;
    StandardModel_v3(snd, lump_get_entry(D_003E8D20, D_003E8E48, 1));
    StandardModel_v5(snd, lump_get_entry(D_003E8D20, D_003E8E58, 1));
    FUN_00181ce8(self);
    self->f74 = 0;
    self->f78 = 0;
    self->fB4 = 1;
    GameObject_v16(self, 1.0f);
    self->fB8 = lump_get_entry(D_003E8D20, D_003E8E68, 1);
    self->fBC = lump_get_entry(D_003E8D20, D_003E8E78, 1);
    self->fC0 = lump_get_entry(D_003E8D20, D_003E8E88, 1);
    FUN_00106570(sl);
    self->slots.s[0].f08 = 1.0f;
    self->slots.s[0].f10 = 1.0f;
    self->slots.s[0].f18 = 0;
    self->slots.count = 1;
    self->slots.s[0].f1C = 0x1205;
    self->slots.s[0].ref = self->fB8;
    FUN_00187bd8(self, StandardModel_v2(snd));
    GameObject_v6(self, self->f08 * 1.6f);
    FUN_00188fd0(self, actor_get_flags(self) & ~0x3000);
    FUN_00188fd0(self, actor_get_flags(self) | 0x11100000800);
    FUN_00188fd0(self, actor_get_flags(self) | 0x04000000);
    FUN_00121e00(self);
    pt->f18 = 50.0f;
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    self->f60 = (s32)((D_003F7278.s >> 16) % 100) < 50;

    v3_sub(&d, &D_006BC900, &D_006BC8F0);
    fwd = d;
    v3_norm(&fwd);
    right = fwd;
    {
        V3 *w = &up;

        up.x = 0.0f;
        up.y = 0.0f;
        w->z = 1.0f;
    v3_zero(&tr);
    v3_zero(&tc);
    v3_cross_direct(&tc, &fwd, w);
    }
    tr = tc;
    if (v3_len2(&tr) > 0.0f) {
        v3_norm(&tr);
        tc = tr;
    }
    v3_copy(&right, &tr);
    v3_zero(&up);
    v3_cross(&tr, &right, &fwd);
    v3_copy(&up, &tr);

    spread = 120.0f;
    rim = 180.0f;
    angle = FUN_00188c60(self);
    sn = FUN_00142c98(angle);
    cs = FUN_00142d50(angle);
    t90 = right;
    v3_scale(&h, &t90, sn);
    tB0 = up;
    v3_scale(&tA0, &tB0, cs);
    v3_add(&hit, &h, &tA0);
    v3_scale(&tc, &hit, reach);
    v3_add(&tr, &D_006BC8F0, &tc);
    GameObject_v2(self, &tr);

    ratio = D_006BC8F0.z / (D_006BC8F0.z - D_006BC900.z);
    h = d;
    v3_scale(&hit, &h, ratio);
    v3_set(&tc, D_006BC8F0.x + hit.x, D_006BC8F0.y + hit.y, D_003FBD38);
    hit = tc;
    h = hit;
    h.z = 0.0f;
    dist = h.x * h.x + h.y * h.y;
    if (dist < 32400.0f) {
        if (dist == h.z) {
            v3_set(&t90, 1.0f, 0.0f, 0.0f);
            h = t90;
        }
        v3_norm(&h);
        t90 = h;
        t90.z = D_003FBD38;
        h.x *= rim;
        h.y *= rim;
        h.z *= rim;
        t90.x = h.x;
        t90.y = h.y;
        hit = t90;
    }

    len = FUN_00188c88(self);
    v3_set(&off, sn * spread * len, cs * spread * len, 0.0f);
    v3_add(&t90, &hit, &off);
    self->f64 = t90;
    t90.x = self->f64.x - tr.x;
    t90.z = goal->z - tr.z;
    t90.y = goal->y - tr.y;
    v3_norm(&t90);
    tA0 = t90;
    ((V2 *)&tA0)->x = t90.x;
    ((V2 *)&tA0)->y = t90.y;
    k = rsqrt_approx(((V2 *)&tA0)->x * ((V2 *)&tA0)->x + ((V2 *)&tA0)->y * ((V2 *)&tA0)->y);
    ((V2 *)&tA0)->x *= k;
    ((V2 *)&tA0)->y *= k;
    flat = *(V2 *)&tA0;
    yaw = FUN_00142d70(t90.y, t90.x);
    GameObject_v4(self, yaw);
    mat_clear(&m);
    {
        Mat33 *pm = &m;

        FUN_00140f80(pm);
        FUN_001417d8(pm, 2, -yaw);
        v3_zero(&rot);
        FUN_001424a8(&rot, pm, &t90);
    }
    self->f70 = -FUN_00142d70(rot.z, rot.x);
    return self;
}
