#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Self {
    VEnt *vt;
    char p4[0x2D0];
    s32 f2D4;           /* 0x2D4 */
} Self;

typedef struct Alvo {
    VEnt *vt;
    char p4[0x498];
    s32 f49C;           /* 0x49C */
} Alvo;

typedef struct Dano {
    Self *dono;         /* 0x00 */
    f32 k;              /* 0x04 */
    V3 v;               /* 0x08 */
    s16 h;              /* 0x14 */
    s32 i;              /* 0x18 */
} Dano;

typedef struct Beam {
    void *fx;           /* 0x00 */
    V3 a;               /* 0x04 */
    V3 b;               /* 0x10 */
    s32 arg;            /* 0x1C */
    Handle owner;       /* 0x20 */
} Beam;

typedef struct Mgr {
    char pad0[0x5C];
    s32 count;          /* 0x5C */
    char pad60[0x194];
    Beam *slot[60];     /* 0x1F4 */
} Mgr;

extern Alvo *D_003F9AB0;
extern struct { u32 seed; } D_003F7278;
extern const char D_003E7EF0[];
extern const char D_003E7F10[];
extern const char D_003E7F20[];
extern void FUN_00258758(Self *, Dano *);
extern s32 lump_get_entry(const char *, const char *, s32);
#ifdef __mips__
extern s32 FUN_00106a88(void *, s32, s32, f32);
#else
extern s32 FUN_00106a88(f32, void *, s32, s32);
#endif
extern void FUN_00106b78(void *, s32, s32);
extern u64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, u64);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_00297f10(V3 *, f32);
extern Mgr *FUN_00296300(void);
extern Beam *FUN_0017c778(s32);
extern void handle_set(Handle *, void *);
extern Obj *handle_target(Handle *);
#ifdef __mips__
extern void *FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern void *FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif

#define VC(R, o, n) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].delta); })

static inline V3 *getpos(void *o) {
    return VC(V3 *, o, 1);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3inc(V3 *o, V3 *a) {
    o->x += a->x;
    o->y += a->y;
    o->z += a->z;
}

static inline void topo(V3 *r, V3 *s, V3 *up, f32 k, void *o) {
    V3 *p;

    p = getpos(o);
    v3set(s, up->x * k, up->y * k, up->z * k);
    v3set(r, p->x + s->x, p->y + s->y, p->z + s->z);
}

static inline void dano_init(Dano *d, Self *s) {
    d->dono = s;
    d->k = 1.0f;
    v3set(&d->v, 0.0f, 0.0f, 0.0f);
    d->h = 0;
    d->i = 0;
}

static inline void handle_init(Handle *h, void *obj) {
    h->p = 0;
    handle_set(h, obj);
}

static inline void beam_init(Beam *p) {
    v3set(&p->a, 0.0f, 0.0f, 0.0f);
    v3set(&p->b, 0.0f, 0.0f, 0.0f);
    handle_init(&p->owner, 0);
}

static inline void beam_set(Beam *p, V3 *a, V3 *b, s32 arg, void *owner) {
    p->a = *a;
    p->b = *b;
    asm("" : "+m"(p->b));
    p->arg = arg;
    handle_set(&p->owner, owner);
}

static inline void beam_start(Beam *p, V3 *pa, V3 *pb) {
    void *o = p->owner.p;
    V3 a = *pa;
    V3 b = *pb;

    if (o != 0) {
        v3inc(&a, getpos(handle_target(&p->owner)));
        v3inc(&b, getpos(handle_target(&p->owner)));
    }
#ifdef __mips__
    p->fx = FUN_0018eb40(&a, &b, 55.0f, 0x258, 8, 0xC800015E, 3.0f);
#else
    p->fx = FUN_0018eb40(&a, &b, 0x258, 8, 0xC800015E, 55.0f, 3.0f);
#endif
}

static inline void feixe(V3 *a, V3 *b, s32 arg) {
    Mgr *m = FUN_00296300();
    s32 i;

    for (i = 0; i < 60; i++) {
        if (m->slot[i] == 0) {
            Beam *p = FUN_0017c778(sizeof(Beam));

            beam_init(p);
            beam_set(p, a, b, arg, 0);
            beam_start(p, a, b);
            m->slot[i] = p;
            m->count++;
            return;
        }
    }
}

void boss_Generator_v23(Self *self) {
    Dano d;
    Alvo *alvo;

    dano_init(&d, self);
    FUN_00258758(self, &d);
    alvo = D_003F9AB0;
    {
        Obj *o = VC(Obj *, VC(Obj *, self, 36), 8);

        ((void (*)(void *, Dano *, f32))o->vt[2].fn)((char *)o + o->vt[2].delta, &d, 1.0f);
    }
    if (alvo && alvo->f49C) {
        if (self->f2D4) {
            s32 a = lump_get_entry(D_003E7EF0, D_003E7F10, 1);
            s32 b = lump_get_entry(D_003E7EF0, D_003E7F20, 1);

#ifdef __mips__
            FUN_00106a88(VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11), a, 2, 0.1f);
#else
            FUN_00106a88(0.1f, VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11), a, 2);
#endif
            FUN_00106b78(VC(void *, VC(Obj *, VC(Obj *, self, 36), 8), 11), b, 6);
        }
        self->f2D4 = 0;
        FUN_00188fd0(self, actor_get_flags(self) & ~0x8000000000ULL);
        D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
        if ((s32)((D_003F7278.seed >> 16) % 100U) < 3) {
            V3 up __attribute__((aligned(16)));
            V3 a __attribute__((aligned(16)));
            union { V3 s; V3 b; } u __attribute__((aligned(16)));
            V3 t __attribute__((aligned(16)));

            v3set(&up, 0.0f, 0.0f, 1.0f);
            topo(&a, &u.s, &up, 90.0f, self);
            topo(&u.b, &t, &up, 90.0f, alvo);
            LightEffect_construct(FUN_0017b380(0xC8), &a, 0, 0, 250.0f, 0.0f, 0.0f, 16.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         140.0f, 140.0f, 1.0f, 0.25f);
            FUN_00297f10(&a, 10.0f);
            feixe(&a, &u.b, 10);
        }
    }
}
