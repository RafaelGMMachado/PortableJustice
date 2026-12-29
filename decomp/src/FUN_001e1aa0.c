#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Bloco {
    char p0[0xC];
    s32 id;
} Bloco;

typedef struct Handle {
    Bloco *p;
} Handle;

typedef struct Self {
    VE *vt;
    char p4[0xBC];
    Handle hC0;     /* 0xC0 */
    char pC4[4];
    Handle hC8;     /* 0xC8 */
    Handle hCC;     /* 0xCC */
    char pD0[0xC];
    f32 fDC;        /* 0xDC */
    char pE0[0x38];
    f32 f118;       /* 0x118 */
    char p11C[0x20];
    Obj *hero;      /* 0x13C */
    char p140[0xC];
    Handle h14C;    /* 0x14C */
    char p150[0x9C];
    Handle h1EC;    /* 0x1EC */
} Self;

extern s32 D_003F7368;
extern Obj *handle_target(Handle *);
extern void handle_set(Handle *, Obj *);
extern void list_free_all(Handle *);
extern u64 actor_get_flags(Obj *);
extern s32 FUN_001ca4f0(Obj *);
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);

#define VC(R, o, n) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].d); })

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3scale(V3 *r, V3 *a, f32 k) {
    v3set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3add(V3 *r, V3 *a, V3 *b) {
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3sub(V3 *r, V3 *a, V3 *b) {
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void topo(V3 *r, V3 *pos, f32 k, V3 *s, V3 *up) {
    v3set(up, 0.0f, 0.0f, 0.5f);
    v3scale(s, up, k);
    v3add(r, pos, s);
}

typedef union { V3 v; Handle h; } Slot;

static inline Obj *pega(Handle *h) {
    return handle_target(h);
}

static inline void poe(Handle *h, Obj *o) {
    handle_set(h, o);
}

static inline void solta(Handle *h) {
    list_free_all(h);
}

static inline s32 longe(V3 *d, f32 r) {
    return r * r < d->x * d->x + d->y * d->y;
}

static inline s32 mesmo_velho(Self *s) {
    return s->hCC.p && s->hC8.p && s->hCC.p->id == s->hC8.p->id;
}

static inline s32 ok1(Handle *h) { return h->p != 0; }
static inline s32 ok2(Handle *h) { s32 r = h->p != 0; return r; }
static inline s32 ok3(Handle *h) { if (h->p) return 1; return 0; }
static inline Bloco *ok4(Handle *h) { return h->p; }
#define T1(h) ((h).p)
#define T2(h) ok2(&(h))
#define T3(h) ok2(&(h))
static inline void copia(Handle *a, Handle *b) { handle_set(a, handle_target(b)); }
static inline Handle *escolhe(Self *self) {
    if (VC(s32, self, 6) == 2) return &self->hC8;
    if (self->hC0.p) { if (self->f118 >= self->fDC) return &self->hC0; return &self->hC8; }
    return &self->hC8;
}
#define COPIA(h) FUN_0025a200(alvo, FUN_0025a298(&self->h));

static inline s32 mesmo_(Self *s) { return ok1(&s->hCC) && ok1(&s->hC8) && s->hCC.p->id == s->hC8.p->id; }

#define mesmo mesmo_
s32 FUN_001e1aa0(Self *self) {
    V3 de __attribute__((aligned(16)));
    Slot a __attribute__((aligned(16)));
    V3 b __attribute__((aligned(16)));
    V3 para __attribute__((aligned(16)));
    V3 dir __attribute__((aligned(16)));
    V3 d __attribute__((aligned(16)));
    Handle *alvo = &self->h14C;
    Handle *ult;

    if (self->h14C.p) {
        V3 *a = VC(V3 *, handle_target(alvo), 1);
        V3 *b = VC(V3 *, self->hero, 1);

        v3sub(&de, a, b);
        if (longe(&de, self->f118))
            handle_set(alvo, 0);
        if (self->h14C.p && (actor_get_flags(handle_target(alvo)) & 0x8000800200ULL))
            handle_set(alvo, 0);
    }
    ult = &self->h1EC;
    if (self->h1EC.p && FUN_001ca4f0(self->hero) == 1) {
        V3 *a = VC(V3 *, handle_target(ult), 1);
        V3 *b = VC(V3 *, self->hero, 1);

        v3sub(&de, a, b);
        if (de.x * de.x + de.y * de.y < 360000.0f) {
            handle_set(alvo, handle_target(ult));
            return 1;
        }
    }
    if (T1(self->hCC)) {
        if (mesmo(self)) {
            if (VC(s32, self, 6) == 2)
                COPIA(hC8)
            else if (T3(self->hC0)) {
                if (self->f118 >= self->fDC)
                    COPIA(hC0)
                else
                    COPIA(hC8)
            } else
                COPIA(hC8)
        } else if (T2(self->hC8))
            COPIA(hC8)
        else if (VC(s32, self, 6) == 1 && T3(self->hC0) && self->f118 > self->fDC)
            COPIA(hC0)
        else if (!(actor_get_flags(handle_target(&self->hCC)) & 0x400000000ULL))
            COPIA(hCC)
        return 1;
    }
    if (T2(self->hC8)) {
        COPIA(hC8)
        return 1;
    }
    if (VC(s32, self, 6) == 2)
        return 0;
    if (T3(self->hC0) && self->f118 > self->fDC) {
        V3 *q;

        {
            V3 *p = VC(V3 *, self->hero, 1);

            topo(&de, p, VC(f32, self->hero, 7), &a.v, &b);
        }
        a.h.p = 0;
        poe(&a.h, handle_target(&self->hC0));
        q = VC(V3 *, pega(&a.h), 1);
        topo(&para, q, VC(f32, pega(&a.h), 7), &dir, &d);
        v3sub(&dir, &para, &de);
        if (FUN_001bc138(D_003F7368, &de, &dir, 0, 1.0f) == -1.0f) {
            handle_set(alvo, handle_target(&self->hC0));
            solta(&a.h);
            return 1;
        }
        solta(&a.h);
    }
    return self->h14C.p != 0;
}
