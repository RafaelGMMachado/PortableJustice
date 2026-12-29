/* FUN_0029ead0: desenho de um objeto com matriz própria (+0x104 = transposta de +0x1D4 e translação de
 * +0x1A0) e transparência pelo contador de +0x180 (hipótese). Mesmo trecho de cor da FUN_0011f5a0. */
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
    char p4[0xE4];
    V3 centro;       /* 0x0E8 */
    char pF4[0x10];
    Mat34 mtx;       /* 0x104 */
    char p134[4];
    char p138[0x4C];
    s32 x184;        /* 0x184 */
    char p188[0x18];
    V3 pos;          /* 0x1A0 */
    char p1AC[0x28];
    f32 rot[3][3];   /* 0x1D4 */
    char p1F8[0x3C];
    f32 escala;      /* 0x234 */
};

extern void FUN_00142318(Mat34 *, f32);
extern void FUN_00142168(Mat34 *, f32, f32, f32);
extern s16 FUN_0029d0b0(void *);
extern u8 FUN_0029d100(void *);
extern void FUN_0017e9c8(s32);
extern void FUN_002576d8(void *, s32, s32, s32, s32);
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

static inline s32 *imin_ref(s32 *a, s32 *b) { return *b < *a ? b : a; }

/* +0x130 lido como palavra de 64 bits: os bits 37 e 40 são os bits 5 e 8 de +0x134 */
union Flags { struct Self s; struct { char p0[0x130]; u64 f; } k; };

#define ATIVO(s) ((((union Flags *)(s))->k.f & 0x12000000000ULL) == 0x2000000000ULL)

void PhProp_v24(struct Self *self)
{
    Mat34 *m = &self->mtx;

    self->x184 = 1;
    {
        f32 a = self->rot[0][0];
        f32 b = self->rot[1][0];
        f32 c = self->rot[2][0];
        f32 d = self->rot[0][1];
        f32 e = self->rot[1][1];
        f32 f = self->rot[2][1];
        f32 g = self->rot[0][2];
        f32 h = self->rot[1][2];
        f32 i = self->rot[2][2];
        f32 j = self->pos.x;
        f32 k = self->pos.y;
        f32 l = self->pos.z;

        self->mtx.m[0] = a;
        self->mtx.m[1] = b;
        self->mtx.m[2] = c;
        self->mtx.m[3] = d;
        self->mtx.m[4] = e;
        self->mtx.m[5] = f;
        self->mtx.m[6] = g;
        self->mtx.m[7] = h;
        self->mtx.m[8] = i;
        self->mtx.m[9] = j;
        self->mtx.m[10] = k;
        self->mtx.m[11] = l;
    }
    FUN_00142318(m, self->escala);
    FUN_00142168(m, -self->centro.x, -self->centro.y, -self->centro.z);
    if (ATIVO(self) && FUN_0029d0b0(self) < 0) {
        s32 lim = 128;
        s32 n = FUN_0029d0b0(self);
        s32 d = FUN_0029d100(self);
        s32 v = (f32)(n < 0 ? -n : n) / (f32)d * 127.0f;

        FUN_0017e9c8(*imin_ref(&lim, &v));
    }
    {
        u32 col = VC(u32, VC(Obj *, self, 39), 10);
        C4 off;
        C4 t;

        /* só ordem (C23): prende os quatro sh; sem isto o escalonador adianta o do alfa */
        __asm__("" : "+m"(t));
        c4_set(&t, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 0);
        off = t;
        FUN_00172608(&off);
    }
    {
        void *a = VC(void *, VC(Obj *, self, 39), 2);
        void *t = VC(void *, VC(Obj *, self, 39), 4);
        s32 frame = VC(s32, VC(Obj *, self, 39), 6);
        V3 pos = self->pos;

        gs_send_registers(a, t, 1, BYREF_ARG(pos), m, 0, frame, 0, 0);
    }
    FUN_00172898();
    FUN_002576d8(VC(void *, self, 39), -2, -2, -2, -2);
    if (ATIVO(self) && FUN_0029d0b0(self) < 0)
        FUN_0017ea50();
}
