/* FUN_0029d150: desenho do efeito com matriz propria e fade pelo contador de +0x180 (hipotese),
 * irmao de FUN_0029ead0. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Self {
    Obj o;
    u16 ang;            /* 0x004 */
    char p6[0xFE];
    Mat34 mtx;          /* 0x104 */
    s32 flags;          /* 0x134 */
    char p138[0x48];
    s16 f180;           /* 0x180 */
    char p182[2];
    s32 f184;           /* 0x184 */
} Self;

/* +0x130 lido como palavra de 64 bits: os bits 37 e 40 sao os bits 5 e 8 de +0x134 */
union Flags { Self s; struct { char p0[0x130]; u64 f; } k; };

extern void FUN_00143018(Mat34 *, V3 *, s16);
extern u8 FUN_0029d100(void *);
extern void FUN_0017e9c8(s32);
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);
extern void FUN_0017ea50(void);

#define ATIVO(s) ((((union Flags *)(s))->k.f & 0x12000000000ULL) == 0x2000000000ULL)
#define VC(T, p, n) ({ Obj *_o = (Obj *)(p); ((T (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].delta); })

static inline s32 *imin_ref(s32 *a, s32 *b) { return *b < *a ? b : a; }

void Prop_v24(Self *self)
{
    V3 pos;

    self->f184 = 1;
    if ((self->flags ^ 1) & 1) {
        Mat34 *m = &self->mtx;

        pos = *VC(V3 *, self, 1);
        FUN_00143018(m, &pos, (s16)(self->ang + 0x4000));
    }
    if (ATIVO(self) && self->f180 < 0) {
        s32 lim = 128;
        s32 d = FUN_0029d100(self);
        s32 n = self->f180;
        s32 v = (f32)(n < 0 ? -n : n) / (f32)d * 127.0f;

        FUN_0017e9c8(*imin_ref(&lim, &v));
    }
    {
        void *a = VC(void *, VC(Obj *, self, 39), 2);
        void *t = VC(void *, VC(Obj *, self, 39), 4);
        s32 frame;

        pos = *VC(V3 *, self, 1);
        frame = VC(s32, VC(Obj *, self, 39), 6);

        gs_send_registers(a, t, 1, &pos, &self->mtx, 0, frame, 0, 0);
    }
    if (ATIVO(self) && self->f180 < 0)
        FUN_0017ea50();
}
