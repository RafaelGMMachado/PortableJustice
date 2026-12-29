#include "../include/function_names.h"
#include "../include/common.h"

/* strncpy da newlib, com cópia de 16 e 8 bytes por vez no EE.
 *
 * Os registradores fixos e os asm vazios só reproduzem a alocação e o escalonamento do original
 * (block/ones dividem $9, big/highs dividem $10, o valor copiado fica em $3). */
#ifdef __mips__
typedef unsigned int u128 __attribute__((mode(TI))); /* lq/sq */

#define ONES ((u64)0x0101010101010101)
#define HIGHS ((u64)0x8080808080808080)
#define PCPYLD(r, a) __asm__("pcpyld %0,%1,%1" : "=r"(r) : "r"(a))
#define PNOR(r, a) __asm__("pnor %0,$0,%1" : "=r"(r) : "r"(a))
#define PSUBB(r, a, b) __asm__("psubb %0,%1,%2" : "=r"(r) : "r"(a), "r"(b))
#define PAND(r, a, b) __asm__("pand %0,%1,%2" : "=r"(r) : "r"(a), "r"(b))
#define PCPYUD(r, a, b) __asm__("pcpyud %0,%1,%2" : "=r"(r) : "r"(a), "r"(b))
#define BARRIER() __asm__("")
#define KEEP(x) __asm__("" : : "r"(x))

char *lib_strncpy(char *dst, const char *src, u32 count) {
    register char *ret __asm__("$8");
    register u32 block __asm__("$9");
    register u32 big __asm__("$10");
    register u64 ones __asm__("$9");
    register u64 highs __asm__("$10");
    register u64 v __asm__("$3");
    register u128 v16 __asm__("$3");
    register s32 align __asm__("$7");
    register s32 small __asm__("$2");
    register u32 n __asm__("$2");
    char *d;
    u64 k, t;
    s32 low, end;
    u128 q;

    __asm__("" : "=r"(ret) : "0"(dst)); /* ret = dst, sem o cse juntar os dois */
    BARRIER();
    align = (s32)src | (s32)dst;
    big = 16;
    BARRIER();
    low = align & 7;
    block = 8;
    KEEP(block);
    if (low == 0) {
        low = align & 15;
        if (low == 0)
            block = big;
        KEEP(block);
        if (low == 0) {
            small = count < block;
            if (small)
                goto bytes;
            k = ONES;
            v16 = *(u128 *)src;
            PCPYLD(ones, k);
            PNOR(v16, v16); /* o original testa ~x no lugar de x: texto ASCII cai no laço de bytes */
            BARRIER();
            k = HIGHS;
            BARRIER();
            PSUBB(t, v16, ones);
            PCPYLD(highs, k);
            PAND(t, t, v16);
            PAND(t, t, highs);
            PCPYUD(v, t, dst); /* só a metade alta de t interessa */
            v = t | v;
            BARRIER();
            d = ret;
            if (v == 0) {
                v16 = *(u128 *)src;
                count -= 16;
                src += 16;
                *(u128 *)d = v16;
                d += 16;
                if (count >= 16) {
                    q = *(u128 *)src;
                    PNOR(v, q);
                    PSUBB(q, q, ones);
                    PAND(q, q, v);
                    PAND(t, q, highs);
                    PCPYUD(v, t, dst);
                    t = t | v;
                    if (t == 0)
                        goto quad;
                }
            }
        } else {
            small = count < block;
            if (small)
                goto bytes;
            v = *(u64 *)src;
            ones = ONES;
            highs = HIGHS;
            t = v - ones;
            v = ~v;
            t &= v;
            t &= highs;
            BARRIER();
            d = ret;
            if (t == 0) {
                do {
                    v = *(u64 *)src;
                copy8:
                    count -= 8;
                    src += 8;
                    end = count < 8;
                    KEEP(dst);
                    *(u64 *)d = v;
                    d += 8;
                    if (end)
                        goto done;
                    t = *(u64 *)src;
                    v = ~t;
                    t -= ones;
                    t &= v;
                    t &= highs;
                } while (t == 0);
            }
        }
    done:
        dst = d;
    }
bytes:
    for (;;) {
        n = count;
        if (count == 0)
            goto fim;
        KEEP(n);
        --count;
        if ((*dst++ = *src++) == 0)
            break;
    }
    while (count-- > 0)
        *dst++ = 0;
fim:
    return ret;
quad: /* 16 bytes já copiados: o resto segue de 8 em 8 */
    v16 = *(u128 *)src;
    goto copy8;
}
#else
char *lib_strncpy(char *dst, const char *src, u32 count) {
    char *ret = dst;

    while (count > 0) {
        --count;
        if ((*dst++ = *src++) == 0)
            break;
    }
    while (count-- > 0)
        *dst++ = 0;
    return ret;
}
#endif
