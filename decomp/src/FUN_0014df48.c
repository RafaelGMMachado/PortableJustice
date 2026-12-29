typedef int s32; typedef int u64t __attribute__((mode(DI)));

extern s32 D_003FAB1C;

/* O montador do jogo completa o desvio de volta deste retorno com um nop (laco curto); o ajuste do
   projeto nao o ve porque ha um rotulo no meio. */
static inline s32 pal_mode(void)
{
    s32 k;
#ifdef __mips__
    asm("li %0,3\n\tnop" : "=r"(k));
#else
    k = 3;
#endif
    return k;
}

void FUN_0014df48(u64t **pkt, s32 half, s32 a2, s32 flags, s32 u1, s32 v1, s32 x0, s32 y0, s32 x1, s32 y1)
{
    s32 odd = flags & 0x10;

    if (odd ? D_003FAB1C == 2 : D_003FAB1C == 3) {
        **pkt = (x0 + 4) | ((y0 + 4) << 16);
        *++*pkt = a2 | (flags << 16);
        *++*pkt = (x1 + 4) | ((y1 + 4) << 16);
        *++*pkt = u1 | (v1 << 16);
        ++*pkt;
    }
    if (!odd ? D_003FAB1C == 2 : D_003FAB1C == pal_mode()) {
        s32 y = (half >> 1) << 4;
        **pkt = (x0 + 4) | ((y + y0) << 16);
        *++*pkt = a2 | (flags << 16);
        *++*pkt = (x1 + 4) | ((y + y1) << 16);
        *++*pkt = u1 | (v1 << 16);
        ++*pkt;
    }
}
