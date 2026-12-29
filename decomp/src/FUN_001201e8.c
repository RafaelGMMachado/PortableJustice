/* FUN_001201e8: desenho de um efeito preso a um ator (hipótese). Copia a matriz e a posição do ator, sobe a
 * posição, soma na translação da matriz e desenha o sprite de +0x18 com a cor dele. Irmã: FUN_0011f5a0.
 * Chamadas virtuais do g++ 2.95: entrada da vtable = { s16 delta; s16 index; fn }. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct H { void *p; } H;

struct Self {
    s32 x0;          /* 0x00 */
    H h;             /* 0x04: handle do ator */
    char p8[0x4];
    V3 pos;          /* 0x0C */
    char spr[0x30];  /* 0x18 */
    char x48[4];     /* 0x48 */
};

extern V3 D_004D5838;

extern void *lib_memset(void *, s32, s32);
extern void *handle_target(void *);
extern void FUN_00259510(void *, void *);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_001427d0(V3 *, Mat34 *, V3 *);
extern void StandardModel_v11(void *, s32);
extern u32 StandardModel_v10(void *);
extern void *StandardModel_v2(void *);
extern void *StandardModel_v4(void *);
extern s32 StandardModel_v6(void *);
extern void FUN_00172608(C4 *);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);

/* chamada virtual: T = tipo devolvido, n = índice na vtable */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })
#define VC1(o, n, a) ({ Obj *_o = (Obj *)(o); ((void (*)(void *, void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta, (a)); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* abs.s por asm: com fabsf a carga seguinte sai do outro lado do abs.s */
static inline f32 fabs_(f32 x)
{
    f32 r;
#ifdef __mips__
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
#else
    r = __builtin_fabsf(x);
#endif
    return r;
}

void EffectFunctionallyStunned_v1(struct Self *self)
{
    Mat34 mtx;
    V3 v;
    Mat34 *m;

    m = &mtx;
    lib_memset(m, 0, sizeof(mtx));
    if (((H *)VC(void *, VC(Obj *, handle_target(&self->h), 38), 6))->p == 0) {
        FUN_00259510(handle_target(&self->h), m);
    } else {
        VC1(VC(Obj *, handle_target(VC(void *, VC(Obj *, handle_target(&self->h), 38), 6)), 37), 12, m);
    }
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    FUN_0017e2c0(VC(void *, VC(Obj *, handle_target(&self->h), 39), 2), BYREF_ARG(D_004D5838), -0x4000, VC(void *, VC(Obj *, VC(Obj *, handle_target(&self->h), 36), 8), 11), 9, &v, 0, 1.0f);
    self->pos = v;
    self->pos.z += fabs_(VC(f32, handle_target(&self->h), 7) - v.z) * 0.5f;
    if (self->pos.z < VC(f32, handle_target(&self->h), 7))
        self->pos.z = VC(f32, handle_target(&self->h), 7);
    FUN_001427d0(&self->pos, &mtx, &self->pos);
    mtx.m[9] += self->pos.x;
    mtx.m[10] += self->pos.y;
    mtx.m[11] += self->pos.z;
    StandardModel_v11(self->spr, 0x64646464);
    {
        u32 col = StandardModel_v10(self->spr);
        C4 off;
        C4 t;

        /* só ordem (C23): prende os quatro sh; sem isto o escalonador adianta o do alfa */
        __asm__("" : "+m"(t));
        c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
        off = t;
        FUN_00172608(&off);
    }
    {
        void *anim = StandardModel_v2(self->spr);
        void *tex = StandardModel_v4(self->spr);
        V3 pos = *VC(V3 *, handle_target(&self->h), 1);
        s32 frame = StandardModel_v6(self->spr);

        gs_send_registers(anim, tex, 0, BYREF_ARG(pos), &mtx, self->x48, frame, 0, 0);
    }
    FUN_00172898();
}
