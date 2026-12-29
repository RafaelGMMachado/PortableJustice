typedef unsigned int u32;

/* Piso do log2: o plzcw conta os bits iguais ao de sinal, fora ele. */
static __inline__ u32 log2u(u32 x)
{
    u32 n;

#ifdef __mips__
    __asm__("plzcw %0,%1" : "=r"(n) : "r"(x >> 1));
#else
    x >>= 1;
    n = x ? __builtin_clz(x) - 1 : 31;
#endif
    n = 31 - n;
    return n;
}

/* log2 do lado da primeira textura para cobrir `size` com até `levels` texturas de lado potência de 2,
 * nenhuma menor que 1 << minLog: escolhe entre o piso e o teto, o que desperdiçar menos. */
u32 FUN_00318990(u32 size, u32 levels, u32 minLog)
{
    u32 lo, up, extra, t, last;

    if ((1u << minLog) >= size)
        return minLog;
    lo = log2u(size);
    extra = lo - minLog;
    t = lo + 1;
    up = t;
    if (t < levels)
        levels = t;
    t = extra;
    t++;
    if (t < levels)
        levels = t;
    last = levels - 1;
    if ((((1u << levels) - 1) << (lo - last)) - size >= (1u << up) - size)
        lo = up;
    return lo;
}
