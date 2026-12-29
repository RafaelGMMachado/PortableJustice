/* FUN_0010c150: atualiza o valor s32 em +0x3C (inclinacao/giro) a partir do analogico do controle,
 * com amortecimento e retorno ao centro. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pad { char p0[0x18]; f32 f18; f32 f1C; f32 f20; } Pad;
typedef struct Obj {
    char p0[0x38];
    s32 i38;
    s32 i3C;
    s32 i40;
    char p44[0xC];
    s32 i50;
    char p54[0x10];
    s16 h64;
    char p66[0x12];
    s16 h78;
    char p7A[6];
    f32 f80;
    char p84[8];
    f32 f8C;
    char p90[0x60];
    s8 cF0;
    char pF1[0xD3];
} Obj;
typedef struct Ent { char p0[0x6C]; struct { char p0[4]; u16 h4; } *p6C; char p70[0x48]; } Ent;

extern s32 D_003F7874;
extern s32 D_003FABF4;
extern s32 D_003FAA60;
extern f32 D_003FABAC;
extern s32 D_003FAC00;
extern s32 D_003FAC04;
extern s32 D_003FABE8;
extern Ent D_006C2D60[];
extern s32 D_00575A38[][8];
extern s32 D_00575A78[][8];

extern Pad *pad_input(s32);
extern s32 FUN_0010a5e8(Obj *);
extern s32 FUN_00144098(s32, s16, s32 *);
extern f32 lib_powf(f32, f32);
extern s32 FUN_001690a0(s32, s32);
extern void FUN_00109db0(Obj *, s32);
extern float sqrtf(float);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
static inline f32 fabs_s(f32 a)
{
    f32 r;
#ifdef __mips__
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
#else
    r = __builtin_fabsf(a);
#endif
    return r;
}
static inline s32 *rmax(s32 *a, s32 *b)
{
    return *a < *b ? b : a;
}
static inline s32 *rmin(s32 *a, s32 *b)
{
    return *a < *b ? a : b;
}

void FUN_0010c150(Obj *self)
{
    s32 s4 = 0, s5 = 0, s0 = 1;
    f32 f21, f20;
    s32 sp0, sp4, lo, hi;
    s32 v, nv, w;
    f32 t, g, d, rate, r, h;

    f21 = 0.0f;
    if (D_003FAA60 & 0x2000000)
        return;
    f20 = f21;
    if (self->f8C != f20)
        return;
    f21 = pad_input(self->i40)->f20;
    f21 = fabs_s(f21);
    if (self->i50 == 0)
        f21 = f21 * 0.594995f;
    if (self->i38 != 0) {
        FUN_00144098(FUN_0010a5e8(self), self->h78, &sp0);
        if (sp0 < 1000) {
            t = (f32)self->i3C * 0.85f;
            if (f20 <= t)
                d = t + 0.5f;
            else
                d = t - 0.5f;
            w = (s32)d;
            if (w < 50) {
                self->i3C = w;
                self->i38 = 0;
            } else {
                self->i3C = w;
            }
        } else {
            self->i3C = self->i3C + self->i38 * 24;
        }
    } else if (f21 > 0.01f) {
        if (D_003FABF4 >= 3) {
            s4 = 1;
        } else if (self->cF0 != 0 && ((f32 *)self)[0xC4 / 4] > 0.7f) {
            nv = (s32)((f32)self->i3C * 0.95f);
            s4 = 1;
            goto store;
        } else {
            f20 = lib_powf(f21, 0.95f) * 24.0f * 8.0f * D_003FABAC;
            if (pad_input(self->i40)->f20 < 0.0f)
                f20 = -f20;
            if (D_003FAC04 != 0)
                f20 = -f20;
            t = (f32)self->i3C;
            d = f20 - t;
            rate = 0.125f;
            goto ease;
        }
    } else if (D_003FAC00 == 0 || self->cF0 != 0 || self->i50 != 0) {
        goto weak;
    } else {
        h = self->f80;
        f20 = 1.0f;
        if (h != f20 || D_003F7874 != 0 || D_003FABF4 <= 0) {
            goto weak;
        } else {
            s0 = FUN_00144098(FUN_0010a5e8(self), 0x3FFF - D_006C2D60[D_003FABE8].p6C->h4, &sp4);
            {
                f32 m = (f32)sp4 / 16000.0f;

                f20 = 1.0f;
                f20 = lib_powf(fmin_s(f20, m), 2.0f);
            }
            f20 = (f32)(s16)(s32)((f32)s0 * 124.0f * f20);
            {
                Pad *a = pad_input(self->i40);
                Pad *b = pad_input(self->i40);
                Pad *c = pad_input(self->i40);
                Pad *d = pad_input(self->i40);

                g = f20 * sqrtf(a->f18 * b->f18 + c->f1C * d->f1C);
            }
            s0 = 0;
            t = (f32)self->i3C;
            d = (f32)(s32)g - t;
            rate = 0.1f;
            goto ease;
        }
    }
    goto done;
ease:
    t = t + d * rate;
    nv = (s32)t;
store:
    self->i3C = (s16)nv;
    goto done;
weak:
    s5 = 1;
done:
    if (s0) {
        lo = -0x112;
        hi = 0x112;
        self->i3C = *rmin(&hi, rmax(&lo, &self->i3C));
    }
    if (s5 && self->i3C != 0) {
        v = self->i3C - (s16)(s32)((f32)self->i3C * 0.25f);
        self->i3C = v;
        if ((v < 0 ? -v : v) < 20)
            self->i3C = 0;
    }
    if (s4 && f21 > 0.5f) {
        D_00575A38[self->i40][0] = 120;
        D_00575A78[self->i40][0] = FUN_001690a0(self->i40, 0);
    }
    FUN_00109db0(self, self->h64 + (s16)(f32)self->i3C);
}
