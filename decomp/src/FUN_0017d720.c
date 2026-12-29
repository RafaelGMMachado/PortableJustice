/* Emite uma tag DMA "ref" para cada trecho visível do modelo (os bits de skip pulam quadros). Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
} Pkt;

typedef struct Res {
    u8 pad00[0x4A];
    s8 frames;       /* 0x4A */
    u8 pad4B[0x19];
    s8 sides;        /* 0x64 */
    u8 pad65[3];
    s32 table[1];    /* 0x68 */
} Res;

static inline void pkt_ref(Pkt *k, s32 a, s32 n)
{
    u64 v = (u64)a << 32;
    v |= 0x30000000;
    v |= n;
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = 0;
    k->tag = (u64 *)k->p;
    k->p += 16;
}

void FUN_0017d720(Pkt *k, Res *m, s64 skip, s32 side)
{
    s32 n = m->frames;
    s32 i;
    s32 cur;
    s32 *e;
    s32 max;

    max = m->sides - 1;
    if (side < 0)
        side = 0;
    if (max < side)
        side = max;
    skip &= ~((s64)1 << n);
    e = m->table;
    e += side * (n + 1);
    cur = *e;
    i = 0;
    if (n >= 0) {
        do {
            if (((s32)skip ^ 1) & 1) {
                if (cur != e[0])
                    pkt_ref(k, cur, (e[0] - cur) >> 4);
                cur = e[1];
            }
            i++;
            skip >>= 1;
            e++;
        } while (i <= n);
    }
}
