#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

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

extern FxMgr *FUN_00296300(void);
#ifdef __mips__ /* operator new: o gcc 2.95 marca o retorno como sem alias so' pelo nome */
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_00296e58(V3 *, f32);
extern void dirty_ParticleEffect_construct(void *, V3 *, s32);
extern void FUN_00297f10();

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

/* agenda um efeito em `src` */
#define ADDFX(func, src, tmp, sz, del) { \
    FxMgr *m_ = FUN_00296300(); \
    void (*fn_)() = func; \
    f32 sz_ = sz; \
    s32 i_; \
    v = src; \
    for (i_ = 0; i_ < 100; i_++) { \
        if (!m_->fx[i_]) { \
            Fx *t_ = __builtin_new(sizeof(Fx)); \
            v3_zero(&t_->pos); \
            tmp = v; \
            t_->delay = (del); \
            t_->size = sz_; \
            t_->fn = fn_; \
            t_->pos = tmp; \
            t_->obj = 0; \
            m_->fx[i_] = t_; \
            if (fn_) t_->obj = 0; \
            m_->nFx++; \
            break; \
        } \
    } }

/* Impacto em `pos`: quatro nuvens, um clarao e dois efeitos agendados (nomes sao hipoteses). */
void FUN_00286958(V3 *pos)
{
    V3 v, pad0, d1, pad1, d2;
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 a = (f32)i / 3.0f;
        void *o = FUN_0017b380(0xC8);

        v = *pos;
        LightEffect_construct(o, &v, 0, 0, 140.0f, 140.0f, 200.0f, 255.0f, 140.0f, 140.0f, 200.0f, 0.0f,
                     32.0f, 125.0f, 1.0f, a * 0.85f);
    }
    FUN_00296e58(pos, 1.0f);
    ADDFX(FUN_00297f10, *pos, d1, 20.0f, 3)
    ADDFX(FUN_00297f10, *pos, d2, 20.0f, 9)
    FUN_00296300();
    dirty_ParticleEffect_construct(FUN_0017b380(0x68), pos, 0);
}
