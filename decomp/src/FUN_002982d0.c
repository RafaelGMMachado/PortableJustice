/* FUN_002982d0: explosao em `pos`, por tipo. 1 a 4: de maior a menor, com fagulhas (2 a 4) e extras sorteados;
 * 5: a grande, com tremor e nove levas de efeitos agendados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { u32 s; } Seed;

typedef struct Fx {
    void (*fn)();       /* 0x00 */
    s32 delay;          /* 0x04 */
    f32 size;           /* 0x08 */
    V3 pos;             /* 0x0C */
    void *obj;          /* 0x18 */
} Fx;

typedef struct FxMgr {
    u8 p0[0x58];
    s32 nFx;            /* 0x58 */
    u8 p5C[8];
    Fx *fx[100];        /* 0x64 */
} FxMgr;

extern Seed D_003F7278;
extern s32 D_003F736C;
extern char D_006CA440[];

extern FxMgr *FUN_00296300(void);
#ifdef __mips__ /* operator new: o gcc 2.95 marca o retorno como sem alias só pelo nome */
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void FUN_0015ead0(s32, f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00296c90(V3 *, f32);
extern void FUN_00296e58(V3 *, f32);
extern void FUN_00297b90(V3 *, f32);
extern void FUN_002994d8(V3 *, V3 *, s32);
extern void FUN_00297a88();
extern void FUN_00297f10();
extern void FUN_00298280();

static inline s32 irnd(void) {
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}
static inline f32 frnd(void) { return irnd() * (1.0f / 65536.0f); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_rand(V3 *v) {
    do {
        v->x = 2.0f * frnd() - 1.0f;
        v->y = 2.0f * frnd() - 1.0f;
        v->z = 2.0f * frnd() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

/* solta 10 pares de fagulhas em direcoes aleatorias */
#define SPARKS(dir, k) \
    for (i = 0; i < 10; i++) { \
        at = *pos; \
        v3_zero(&dir); \
        v3_rand(&dir); \
        t = dir; \
        v3_scale(&v, &t, k); \
        v.z += frnd() * 25.0f; \
        FUN_0018b7e0(D_006CA440, &at, &v, 0.0f); \
        FUN_0018b7e0(D_006CA440, &at, &v, 0.0f); \
    }

/* agenda um efeito em `src`; `v` e `d1` sao as copias dos parametros por valor do C++ */
#define ADDFX(func, src, sz, del) { \
    FxMgr *m_ = FUN_00296300(); \
    void (*fn_)() = func; \
    f32 sz_ = sz; \
    s32 i_; \
    v = src; \
    for (i_ = 0; i_ < 100; i_++) { \
        if (!m_->fx[i_]) { \
            Fx *t_ = __builtin_new(sizeof(Fx)); \
            v3_zero(&t_->pos); \
            d1 = v; \
            t_->delay = (f32)(del); \
            t_->size = sz_; \
            t_->fn = fn_; \
            t_->pos = d1; \
            t_->obj = 0; \
            m_->fx[i_] = t_; \
            if (fn_) t_->obj = 0; \
            m_->nFx++; \
            break; \
        } \
    } }

void FUN_002982d0(V3 *pos, s32 kind) {
    V3 at, v, t, d1, d2; /* vagas 0x00 a 0x40, divididas entre os casos */
    s32 i;

    if (kind == 1) {
        FUN_00296c90(pos, 1.0f);
    } else if (kind == 2) {
        FUN_00296c90(pos, 0.9f);
        if ((u32)irnd() % 100 < 8) FUN_00296c90(pos, 2.0f);
        SPARKS(d1, 15.0f)
    } else if (kind == 3) {
        FUN_00296c90(pos, 0.75f);
        if ((u32)irnd() % 100 < 8) FUN_00296c90(pos, 2.0f);
        if ((u32)irnd() % 100 == 0) {
            FUN_00296e58(pos, 1.0f);
            if (!(D_003F736C & 1)) FUN_00297b90(pos, 50.0f);
        }
        SPARKS(d2, 15.0f)
    } else if (kind == 4) {
        FUN_00296c90(pos, 0.6f);
        if ((u32)irnd() % 100 < 8) FUN_00296c90(pos, 1.5f);
        if ((u32)irnd() % 100 < 4) {
            FUN_00296e58(pos, 1.0f);
            if (!(D_003F736C & 1)) FUN_00297b90(pos, 50.0f);
        }
        SPARKS(d1, 35.0f)
    } else if (kind == 5) {
        FUN_0015ead0(0, 20.0f);
        at = *pos;
        at.z += 10.0f;
        FUN_002994d8(pos, &at, 180);
        FUN_002994d8(pos, &at, 120);
        for (i = 0; i < 15; i++) ADDFX(FUN_00297f10, at, 20.0f, i * 15)
        at.z += 30.0f;
        ADDFX(FUN_00297a88, at, 4.0f, 2)
        at.z += 30.0f;
        at.x = pos->x + frnd() * 20.0f;
        at.y = pos->y + frnd() * 20.0f;
        ADDFX(FUN_00297a88, at, 4.0f, 4)
        at.z += 30.0f;
        at.x = pos->x + frnd() * 20.0f;
        at.y = pos->y + frnd() * 20.0f;
        ADDFX(FUN_00297a88, at, 4.0f, 9)
        at.z += 30.0f;
        at.x = pos->x + frnd() * 20.0f;
        at.y = pos->y + frnd() * 20.0f;
        ADDFX(FUN_00297a88, at, 4.0f, 15)
        at.z += 10.0f;
        ADDFX(FUN_00297f10, at, 50.0f, 12)
        ADDFX(FUN_00297f10, at, 50.0f, 17)
        ADDFX(FUN_00297f10, at, 50.0f, 18)
        ADDFX(FUN_00298280, *pos, -1.0f, 25)
    }
}
