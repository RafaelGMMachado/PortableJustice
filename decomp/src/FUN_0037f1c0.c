#include "../include/common.h"

/* __divdi3 da libgcc2 do gcc 2.95 (libgcc2.c + longlong.h). D_003F6810 = __clz_tab desta unidade.
 * Casa com as flags: sony-2.9-991111-01 -O2 -G0 */

typedef union {
    struct {
        s32 low;
        s32 high;
    } s;
    s64 ll;
} DIunion;

extern const u8 D_003F6810[256];

/* Na longlong.h é (1L << 16): a conta em 64 bits faz parte do código gerado. */
#define LL_B ((s64)1 << 16)
#define LL_LOW(t) ((u32)(t) % LL_B)
#define LL_HIGH(t) ((u32)(t) / LL_B)

#define SUB_DDMMSS(sh, sl, ah, al, bh, bl) \
    do { \
        u32 x_; \
        x_ = (al) - (bl); \
        (sh) = (ah) - (bh) - (x_ > (al)); \
        (sl) = x_; \
    } while (0)

#ifdef __mips__
#define UMUL_PPMM(w1, w0, u, v) __asm__("multu %2,%3" : "=l"(w0), "=h"(w1) : "d"(u), "d"(v))
#else
#define UMUL_PPMM(w1, w0, u, v) \
    do { \
        u64 p_ = (u64)(u) * (v); \
        (w1) = (u32)(p_ >> 32); \
        (w0) = (u32)p_; \
    } while (0)
#endif

#define UDIV_QRNND(q, r, n1, n0, d) \
    do { \
        u32 d1_, d0_, q1_, q0_; \
        u32 r1_, r0_, m_; \
        d1_ = LL_HIGH(d); \
        d0_ = LL_LOW(d); \
        r1_ = (n1) % d1_; \
        q1_ = (n1) / d1_; \
        m_ = q1_ * d0_; \
        r1_ = r1_ * LL_B | LL_HIGH(n0); \
        if (r1_ < m_) { \
            q1_--, r1_ += (d); \
            if (r1_ >= (d)) \
                if (r1_ < m_) \
                    q1_--, r1_ += (d); \
        } \
        r1_ -= m_; \
        r0_ = r1_ % d1_; \
        q0_ = r1_ / d1_; \
        m_ = q0_ * d0_; \
        r0_ = r0_ * LL_B | LL_LOW(n0); \
        if (r0_ < m_) { \
            q0_--, r0_ += (d); \
            if (r0_ >= (d)) \
                if (r0_ < m_) \
                    q0_--, r0_ += (d); \
        } \
        r0_ -= m_; \
        (q) = q1_ * LL_B | q0_; \
        (r) = r0_; \
    } while (0)

#define SI_TYPE_SIZE 32

/* O ramo do for nunca roda, mas é da macro original: a nota de laço que ele deixa alinha o rótulo
 * seguinte em 8 bytes (sem ele faltam os nop). */
#define COUNT_LEADING_ZEROS(count, x) \
    do { \
        u32 xr_ = (x); \
        u32 a_; \
        if (SI_TYPE_SIZE <= 32) { \
            a_ = xr_ < (1 << 16) ? (xr_ < (1 << 8) ? 0 : 8) : (xr_ < (1 << 24) ? 16 : 24); \
        } else { \
            for (a_ = SI_TYPE_SIZE - 8; a_ > 0; a_ -= 8) \
                if (((xr_ >> a_) & 0xff) != 0) \
                    break; \
        } \
        (count) = 32 - (D_003F6810[xr_ >> a_] + a_); \
    } while (0)

static inline s64 negdi2(s64 u) {
    DIunion w;
    DIunion uu;

    uu.ll = u;
    w.s.low = -uu.s.low;
    w.s.high = -uu.s.high - ((u32)w.s.low > 0);
    return w.ll;
}

static inline u64 udivmoddi4(u64 n, u64 d, u64 *rp) {
    DIunion ww;
    DIunion nn, dd;
    DIunion rr;
    u32 d0, d1, n0, n1, n2;
    u32 q0, q1;
    u32 b, bm;

    nn.ll = n;
    dd.ll = d;
    d0 = dd.s.low;
    d1 = dd.s.high;
    n0 = nn.s.low;
    n1 = nn.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            COUNT_LEADING_ZEROS(bm, d0);
            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }
            UDIV_QRNND(q0, n0, n1, n0, d0);
            q1 = 0;
        } else {
            if (d0 == 0)
                d0 = 1 / d0; /* divisão por zero de propósito */
            COUNT_LEADING_ZEROS(bm, d0);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                UDIV_QRNND(q1, n1, n2, n1, d0);
            }
            UDIV_QRNND(q0, n0, n1, n0, d0);
        }
        if (rp != 0) {
            rr.s.low = n0 >> bm;
            rr.s.high = 0;
            *rp = rr.ll;
        }
    } else {
        if (d1 > n1) {
            q0 = 0;
            q1 = 0;
            if (rp != 0) {
                rr.s.low = n0;
                rr.s.high = n1;
                *rp = rr.ll;
            }
        } else {
            COUNT_LEADING_ZEROS(bm, d1);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    SUB_DDMMSS(n1, n0, n1, n0, d1, d0);
                } else {
                    q0 = 0;
                }
                q1 = 0;
                if (rp != 0) {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            } else {
                u32 m1, m0;

                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                UDIV_QRNND(q0, n1, n2, n1, d1);
                UMUL_PPMM(m1, m0, q0, d0);
                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    SUB_DDMMSS(m1, m0, m1, m0, d1, d0);
                }
                q1 = 0;
                if (rp != 0) {
                    SUB_DDMMSS(n1, n0, n1, n0, m1, m0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }
    ww.s.low = q0;
    ww.s.high = q1;
    return ww.ll;
}

s64 FUN_0037f1c0(s64 u, s64 v) {
    s64 c = 0;
    DIunion uu, vv;
    s64 w;

    uu.ll = u;
    vv.ll = v;
    if (uu.s.high < 0)
        c = ~c, uu.ll = negdi2(uu.ll);
    if (vv.s.high < 0)
        c = ~c, vv.ll = negdi2(vv.ll);
    w = udivmoddi4(uu.ll, vv.ll, (u64 *)0);
    if (c)
        w = negdi2(w);
    return w;
}
