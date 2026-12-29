/* FUN_001f75c0: desenho de um objeto com a cor RGBA de +0x58 e a matriz montada da posição, da direção
 * oposta a +0xB8 e da escala (hipótese). Mesmo trecho de cor da FUN_0011f5a0. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x54];
    u32 cor; /* 0x58 */
    char p5C[0x34];
    char anim[0x28]; /* 0x90 */
    V3 dir;          /* 0xB8 */
    s32 tempo;       /* 0xC4 */
};

extern s32 D_003F736C;

extern void FUN_00143180(Mat34 *, BYREF(V3), BYREF(V3), f32);
extern void FUN_0017e9c8(s32);
extern void FUN_00172608(C4 *);
extern s32 gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);
extern void *lib_memset(void *, s32, s32);

/* chamada virtual: T = tipo devolvido, n = índice na vtable */
#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void c4_set(C4 *c, s32 r, s32 g, s32 b, s32 a)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = a;
}

static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(Mat34)); }

static inline void v3_neg(V3 *r, V3 *a)
{
    f32 x = -a->x, y = -a->y, z = -a->z;

    r->x = x;
    r->y = y;
    r->z = z;
}

void Power_Flyer_v24(struct Self *self)
{
    V3 pos = *VC(V3 *, self, 1);

    {
        u32 col = self->cor;
        C4 off;
        C4 t;

        c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
        off = t;
        FUN_00172608(&off);
    }
    {
        Mat34 mtx;
        V3 p;
        V3 d;

        mzero(&mtx);
        {
            Mat34 *m = &mtx;

            p = *VC(V3 *, self, 1);
            v3_neg(&d, &self->dir);
            FUN_00143180(m, BYREF_ARG(p), BYREF_ARG(d), VC(f32, self, 15));
            FUN_0017e9c8((s8)((f32)((self->cor >> 24) & 0xFF) / 255.0f * 127.0f));
            {
                void *a = VC(void *, VC(Obj *, self, 39), 2);
                void *t = VC(void *, VC(Obj *, self, 39), 4);
                s32 frame = VC(s32, VC(Obj *, self, 39), 6);

                gs_send_registers(a, t, 0, BYREF_ARG(pos), m, self->anim, frame, 0, 0);
            }
        }
    }
    self->tempo = D_003F736C;
    FUN_0017ea50();
    FUN_00172898();
}
