/* FUN_002f8cf0: desenho do sprite de +0xC8 preso ao próprio ator, girado por +0x5C e +0x70, e avanço da
 * animação dele (hipótese). Mesmo trecho de cor da FUN_0011f5a0. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x58];
    s16 ang1;        /* 0x5C */
    char p5E[0x12];
    s16 ang0;        /* 0x70 */
    char p72[0x56];
    char spr[0x318]; /* 0xC8 */
    char x3E0[4];    /* 0x3E0 */
};

extern s32 D_003F7368;

extern void *FUN_00374bec(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern void FUN_00141bf0(void *, s32, s32);
extern u32 FUN_002bf4e8(void *);
extern void FUN_00172608(C4 *);
extern void FUN_0017e9c8(s32);
extern void *FUN_002bf438(void *);
extern void *FUN_002bf480(void *);
extern s32 FUN_002bf490(void *);
extern void FUN_00180560(void *, void *, s32, V3, Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);
extern f32 FUN_001b59c8(s32, void *);
extern void FUN_002bf520(void *, f32);
extern f32 FUN_002bf518(void *);
extern s32 FUN_001804c8(void *, s32, f32, f32, Mat34 *, s32, void *, s32);

/* chamada virtual: T = tipo devolvido, n = índice na vtable */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

void FUN_002f8cf0(struct Self *self)
{
    Mat34 mtx;

    {
        Mat34 *m = &mtx;

        FUN_00374bec(m, 0, sizeof(mtx));
        FUN_00259510(self, m);
        FUN_00141bf0(m, 1, self->ang1);
        FUN_00141bf0(m, 0, self->ang0);
    }
    {
        u32 col = FUN_002bf4e8(self->spr);
        {
            C4 off;
            C4 t;

            c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
            off = t;
            FUN_00172608(&off);
        }
        FUN_0017e9c8((s32)((f32)((col >> 24) & 0xFF) / 255.0f * 128.0f));
    }
    {
        void *anim = FUN_002bf438(self->spr);
        void *tex = FUN_002bf480(self->spr);
        V3 pos = *VC(V3 *, self, 1);
        s32 frame = FUN_002bf490(self->spr);

        FUN_00180560(anim, tex, 0, pos, &mtx, self->x3E0, frame, 0, 0);
    }
    FUN_00172898();
    FUN_0017ea50();
    FUN_002bf520(self->spr, FUN_001b59c8(D_003F7368, self));
    {
        void *anim = FUN_002bf438(self->spr);
        f32 a = FUN_002bf518(self->spr);
        f32 b = VC(f32, self, 15);

        FUN_001804c8(anim, 1, a, b, &mtx, FUN_002bf490(self->spr), self->x3E0, 0);
    }
}
