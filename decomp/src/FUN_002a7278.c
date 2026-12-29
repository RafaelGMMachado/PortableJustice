#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Dono {
    char *vt;
    s16 ang;        /* 0x4 */
    char pad6[0x12];
    f32 raio;       /* 0x18 */
    char pad1C[0x40];
    s32 estado;     /* 0x5C */
} Dono;

typedef struct Self {
    Dono *dono;     /* 0x0 */
    s32 h4;
    s32 anel[3];    /* 0x8 */
    char pad14[0x18];
    s32 raioH;      /* 0x2C */
    s32 tempo;      /* 0x30 */
    f32 forca;      /* 0x34 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern void FUN_002a8330(Dono *, s32);
extern f32 FUN_00142d50(s16);
extern f32 FUN_00142c98(s16);
extern s32 FUN_0018edf8(s32);
#ifdef __mips__
extern s32 FUN_0018eb40(f32, f32, V3 *, V3 *, s32, s32, s32);
/* asm vazio, sem codigo: ocupa a segunda vaga do ciclo do li.s $f12 no sched2; sem ele o move a0 sobe. */
#define CRIA(p, q) ({ asm("" : "=m"(*(p)) : "m"(*(p))); FUN_0018eb40(5.0f, 1.0f, p, q, 0x384, 0x20, -0xA); })
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, s32, f32, f32);
#define CRIA(p, q) FUN_0018eb40(p, q, 0x384, 0x20, -0xA, 5.0f, 1.0f)
#endif
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);

#define VT(o, off) ((VE *)((o)->vt + (off)))
#define CALL0(R, o, off) ({ Dono *_o = (o); ((R (*)(void *))VT(_o, off)->fn)((char *)_o + VT(_o, off)->d); })

static inline u32 sorteio(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline u32 resto(u32 a, u32 b) {
    return a % b;
}

static inline void direcao(V3 *r, Dono *o) {
    f32 s = FUN_00142d50(o->ang);
    f32 c = FUN_00142c98(o->ang);

    r->x = s;
    r->y = -c;
    r->z = 0.0f;
}

static inline void vmul(V3 *r, V3 *v, f32 k) {
    r->x = v->x * k;
    r->y = v->y * k;
    r->z = v->z * k;
}

static inline void vsoma(V3 *a, V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vsub(V3 *a, V3 *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline s32 igual(s32 v, s32 k) {
    return v == k;
}

void PlasmaForceFieldEffect_v2(Self *self) {
    V3 a;
    V3 b;
    V3 p;
    V3 q;
    V3 d1;
    V3 d2;
    s32 comp;
    s32 i;
    f32 passo;

    if (igual(self->dono->estado, 2)) {
        return;
    }
    if (self->dono->estado == 1) {
        if (--self->tempo < 0) {
            FUN_002a8330(self->dono, 2);
        }
        self->forca = (f32)self->tempo / 90.0f;
        if ((s32)resto(sorteio(), 100) < 75) {
            return;
        }
    }
    a = *CALL0(V3 *, self->dono, 0x8);
    b = *CALL0(V3 *, self->dono, 0x8);
    direcao(&d1, self->dono);
    vmul(&q, &d1, self->dono->raio);
    vmul(&p, &q, 1.1f);
    vsoma(&a, &p);
    direcao(&d2, self->dono);
    vmul(&q, &d2, self->dono->raio);
    vmul(&p, &q, 1.1f);
    vsub(&b, &p);
    {
        p = a;
        q = b;

        p.z += CALL0(f32, self->dono, 0x38);
        q.z += CALL0(f32, self->dono, 0x38);
        comp = (s32)(self->forca * 150.0f);
        if (!FUN_0018edf8(self->raioH)) {
            self->raioH = CRIA(&p, &q);
        }
        FUN_0018ee58(self->raioH, &p, &q, comp, 0x384);
        passo = CALL0(f32, self->dono, 0x38) * 0.25f;
        for (i = 0; i < 3; i++) {
            p.z = q.z = q.z - passo;
            if (!FUN_0018edf8(self->anel[i])) {
                self->anel[i] = CRIA(&p, &q);
            }
            FUN_0018ee58(self->anel[i], &p, &q, comp, 0x384);
        }
    }
}
