/* FUN_002ac2b8: desenho do sprite de +0x120 preso ao próprio ator, com a matriz dele ampliada em 5%
 * (hipótese). Mesmo trecho de cor da FUN_0011f5a0. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct H { void *p; } H;

struct Self {
    Obj o;
    char p4[0x11C];
    char spr[4];     /* 0x120 */
};

extern void FUN_0026cbb0(void *);
extern void FUN_00259510(void *, void *);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00142318(Mat34 *, f32);
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern u32 FUN_002bf4e8(void *);
extern void *FUN_002bf438(void *);
extern void *FUN_002bf480(void *);
extern s32 FUN_002bf490(void *);
extern void FUN_00172608(C4 *);
extern void FUN_00180560(void *, void *, s32, V3, Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);
extern void *FUN_00374bec(void *, s32, s32);

/* chamada virtual: T = tipo devolvido, n = índice na vtable */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

static inline void mzero(Mat34 *m) { FUN_00374bec(m, 0, sizeof(Mat34)); }

void FUN_002ac2b8(struct Self *self)
{
    FUN_0026cbb0(self);
    if (VC(s32, VC(Obj *, self, 39), 8) == 0 && ((H *)VC(void *, VC(Obj *, self, 38), 6))->p == 0) {
        Mat34 mtx;
        Mat34 esc;
        Mat34 *m = &mtx;

        FUN_00374bec(m, 0, sizeof(mtx));
        FUN_00259510(self, m);
        mzero(&esc);
        {
            Mat34 *e = &esc;

            FUN_00140fb0(e);
            FUN_00142318(e, 1.05f);
            FUN_00141618(m, e, m);
        }
        {
            u32 col = FUN_002bf4e8(self->spr);
            C4 off;
            C4 t;

            /* só ordem (C23): prende os quatro sh; sem isto o escalonador adianta o do alfa */
            __asm__("" : "+m"(t));
            c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
            off = t;
            FUN_00172608(&off);
        }
        {
            void *anim = FUN_002bf438(self->spr);
            void *tex = FUN_002bf480(self->spr);
            V3 pos = *VC(V3 *, self, 1);
            s32 frame = FUN_002bf490(self->spr);

            FUN_00180560(anim, tex, 0, pos, m, 0, frame, 0, 0);
        }
        FUN_0017ea50();
        FUN_00172898();
    }
}
