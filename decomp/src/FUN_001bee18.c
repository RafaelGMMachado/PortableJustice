#include "../include/function_names.h"
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { char *n[3]; } Nomes;
typedef struct { s32 w[4]; } Texto;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
} Obj;

typedef struct Ator {
    char *vt;
    char pad4[0x3D8];
    s32 h3DC;       /* 0x3DC */
} Ator;

typedef struct Ctl {
    s32 tipo;       /* 0x0 */
    char pad4[0x68];
    Ator *ator;     /* 0x6C */
} Ctl;

typedef struct Self {
    char pad0[0x594];
    s8 nivel[0xC];  /* 0x594 */
    f32 fator;      /* 0x5A0 */
    char pad5A4[4];
    Ctl *ctl;       /* 0x5A8 */
} Self;

extern Nomes D_003D5F00;
extern char D_003D5F10[];
extern char *D_003A9DA8[];
extern char *D_003A9DE8[];
extern struct { Obj *p; } D_003F7540;
extern f32 sqrtf(f32);
extern s32 FUN_001cd0c0(Ctl *);
extern unsigned char FUN_001aa720(Ctl *, s32);
extern void gads_manager_create(void);
extern void string_key_make(Texto *, char *);
extern f32 FUN_001ac7d0(s32, s32, s32, char *);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void vmul(V3 *r, V3 v, f32 k) {
    r->x = v.x * k;
    r->y = v.y * k;
    r->z = v.z * k;
}

static inline void vsoma(V3 *a, V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline s8 chama(VE *e, char *th, char *x, char *y, char *z) {
    Texto a;
    Texto b;
    Texto c;

    string_key_make(&a, x);
    string_key_make(&b, y);
    string_key_make(&c, z);
    return ((s8 (*)(void *, Texto *, Texto *, Texto *))e->fn)(th, &a, &b, &c);
}

typedef union {
    V3 t;
    Nomes nomes;
} Rasc;

V3 FUN_001bee18(Self *self, Obj *alvo, s32 i) {
    V3 r;

    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    if (alvo != 0) {
        s8 *base = self->nivel;
        s8 *p = base + i;
        Ator *ator = self->ctl->ator;
        s32 n = *p;
        Rasc u;

        v3set(&u.t,
              CALL0(V3 *, alvo, 0x8)->x - CALL0(V3 *, ator, 0x8)->x,
              CALL0(V3 *, alvo, 0x8)->y - CALL0(V3 *, ator, 0x8)->y,
              CALL0(V3 *, alvo, 0x8)->z - CALL0(V3 *, ator, 0x8)->z);
        r = u.t;
        vscale(&r, 1.0f / sqrtf(vdot(&r, &r)));
        if (n == 0) {
            s32 som;
            s32 k2;
            char *ani;
            char *classe;
            char *nome;
            Obj *mgr;

            u.nomes = D_003D5F00;
            som = FUN_001cd0c0(self->ctl);
            k2 = FUN_001aa720(self->ctl, som);
            classe = D_003A9DA8[self->ctl->tipo];
            nome = u.nomes.n[i];
            ani = D_003A9DE8[k2];
            if (D_003F7540.p == 0) {
                gads_manager_create();
            }
            mgr = D_003F7540.p;
            {
                VE *e = VT(mgr, 0x58);
                char *th = (char *)mgr + e->d;
                n = chama(e, th, classe, nome, ani);
            }
            if (self->fator < 0.001f) {
                self->fator = FUN_001ac7d0(self->ctl->tipo, som, 2, D_003D5F10);
            }
            n = (s8)(n + (s32)(self->fator * (f32)n));
            *p = n;
        }
        {
            f32 k = (f32)n * 100.0f;

            vmul(&u.t, r, k);
            vsoma(&r, &u.t);
            if ((u32)i < 2) {
                r.z = k;
                if (ator->h3DC != 0) {
                    r.z = k * -0.5f;
                }
            }
        }
    }
    return r;
}
