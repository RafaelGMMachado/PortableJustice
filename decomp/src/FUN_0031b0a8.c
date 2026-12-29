typedef signed char s8; typedef int s32; typedef unsigned int u32;

typedef struct { s32 f[4]; } Flags;
typedef struct { s32 v[0x110]; } Block;

/* Para cada entrada i, grava em dst[i] os valores a..d das flags zeradas, avançando idx[i].
 * O lb $0 só traz para o cache o próximo bloco (sem efeito fora do EE). */
void FUN_0031b0a8(Flags *fl, s32 n, Block *dst, s32 *idx, s32 a, s32 b, s32 c, s32 d) {
    s32 i;
    s32 k;
    s32 *cur;

    k = idx[0];
    cur = dst[0].v;
    for (i = 0; i < n - 1; i++) {
        s32 *next = dst[i + 1].v;
        s32 nk = idx[i + 1];
#ifdef __mips__
        asm volatile("lb $0, 0(%0)" : : "r"((__SIZE_TYPE__)nk * 4 + (__SIZE_TYPE__)next));
#endif
        {
            s32 e0 = !fl->f[0];
            s32 e1 = !fl->f[1];
            s32 e2 = !fl->f[2];
            s32 e3 = !fl->f[3];
            cur[k] = e0 ? a : 0; k += e0;
            cur[k] = e1 ? b : 0; k += e1;
            cur[k] = e2 ? c : 0; k += e2;
            cur[k] = e3 ? d : 0; k += e3;
        }
        fl++;
        idx[i] = k;
        cur = next;
        k = nk;
    }
    {
        s32 e0 = !fl->f[0];
        s32 e1 = !fl->f[1];
        s32 e2 = !fl->f[2];
        s32 e3 = !fl->f[3];
        cur[k] = e0 ? a : 0; k += e0;
        cur[k] = e1 ? b : 0; k += e1;
        cur[k] = e2 ? c : 0; k += e2;
        cur[k] = e3 ? d : 0; k += e3;
    }
    idx[n - 1] = k;
}
