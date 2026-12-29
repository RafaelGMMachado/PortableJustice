#include "../include/common.h"

typedef union {
    f32 value;
    u32 word;
} FloatWord;

#define GET_FLOAT_WORD(i, d) \
    do {                     \
        FloatWord gf_u;      \
        gf_u.value = (d);    \
        (i) = gf_u.word;     \
    } while (0)

#define SET_FLOAT_WORD(d, i) \
    do {                     \
        FloatWord sf_u;      \
        sf_u.word = (i);     \
        (d) = sf_u.value;    \
    } while (0)

extern const s32 D_003F53A8[]; /* two_over_pi */
extern const s32 D_003F56C0[]; /* npio2_hw */

s32 FUN_00373350(f32 *x, f32 *y, s32 e0, s32 nx, s32 prec, const s32 *ipio2); /* __kernel_rem_pio2f */
f32 FUN_00374758(f32 x);                                                      /* fabsf */

/* macros, e não `static const`: o objeto não pode ter .rodata própria */
#define zero 0.0000000000e+00f
#define half 5.0000000000e-01f
#define two8 2.5600000000e+02f
#define invpio2 6.3661980629e-01f /* 0x3f22f984 */
#define pio2_1 1.5707855225e+00f /* 0x3fc90f80 */
#define pio2_1t 1.0804334124e-05f /* 0x37354443 */
#define pio2_2 1.0804273188e-05f /* 0x37354400 */
#define pio2_2t 6.0770999344e-11f /* 0x2e85a308 */
#define pio2_3 6.0770943833e-11f /* 0x2e85a300 */
#define pio2_3t 6.1232342629e-17f /* 0x248d3132 */

/* __ieee754_rem_pio2f da fdlibm */
s32 FUN_003718d8(f32 x, f32 *y) {
    f32 z, w, t, r, fn;
    f32 tx[3];
    s32 i, j, n, ix, hx;
    s32 e0, nx;

    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4016cbe4) {
        if (hx > 0) {
            z = x - pio2_1;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - pio2_1t;
                y[1] = (z - y[0]) - pio2_1t;
            } else {
                z -= pio2_2;
                y[0] = z - pio2_2t;
                y[1] = (z - y[0]) - pio2_2t;
            }
            return 1;
        } else {
            z = x + pio2_1;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z + pio2_1t;
                y[1] = (z - y[0]) + pio2_1t;
            } else {
                z += pio2_2;
                y[0] = z + pio2_2t;
                y[1] = (z - y[0]) + pio2_2t;
            }
            return -1;
        }
    }
    if (ix <= 0x43490f80) {
        t = FUN_00374758(x);
        n = (s32)(t * invpio2 + half);
        fn = (f32)n;
        r = t - fn * pio2_1;
        w = fn * pio2_1t;
        if (n < 32 && (ix & 0xffffff00) != D_003F56C0[n - 1]) {
            y[0] = r - w;
        } else {
            u32 high;
            j = ix >> 23;
            y[0] = r - w;
            GET_FLOAT_WORD(high, y[0]);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * pio2_2;
                r = t - w;
                w = fn * pio2_2t - ((t - r) - w);
                y[0] = r - w;
                GET_FLOAT_WORD(high, y[0]);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * pio2_3;
                    r = t - w;
                    w = fn * pio2_3t - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }
    if (ix >= 0x7f800000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    e0 = (ix >> 23) - 134;
    SET_FLOAT_WORD(z, ix - ((s32)e0 << 23));
    for (i = 0; i < 2; i++) {
        tx[i] = (f32)((s32)(z));
        z = (z - tx[i]) * two8;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == zero)
        nx--;
    n = FUN_00373350(tx, y, e0, nx, 2, D_003F53A8);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
