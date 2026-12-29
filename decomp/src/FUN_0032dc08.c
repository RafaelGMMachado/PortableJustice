/* Descompressor ADPCM do som do SWF: mono/estéreo, saída de 16 ou 8 bits. Nomes são hipóteses. */
#include "../include/common.h"

static inline s16 lo16(s64 *p)
{
    return *p;
}

static inline u8 lo8(s64 *p)
{
    return *p;
}

typedef struct {
    char pad000[0x4A8];
    /* 0x4A8 */ s64 samples; /* amostras já lidas; a cada 4096 vem um cabeçalho */
} Obj;

extern s32 *D_003AA670[];  /* tabela de índices por nº de bits */
extern s32 D_003ED268[];   /* tabela de passos */

extern u64 FUN_0032af18(Obj *self, s64 n);
extern s64 FUN_0032aeb8(Obj *self, s64 n);

void FUN_0032dc08(Obj *self, s64 n, s32 stereo, s32 is16, void *out)
{
    s64 valpred[2];
    s32 index[2];
    s32 bits;
    s32 *table;
    s32 signmask, k0;

    {
        s32 i;

        for (i = 0; i < 2; i++) {
            valpred[i] = 0;
            index[i] = 0;
        }
    }
    bits = (s32)FUN_0032af18(self, 2) + 2;
    table = D_003AA670[bits - 2];
    k0 = 1 << (bits - 2);
    signmask = 1 << (bits - 1);

    if (is16) {
        s16 *dst = out;

        if (!stereo) {
            s64 vp = valpred[0];
            s32 ind = index[0];
            s64 ns = self->samples;

            while (n-- > 0) {
                ns++;
                if ((ns & 0xFFF) == 1) {
                    vp = FUN_0032aeb8(self, 16);
                    if (dst)
                        *dst++ = vp;
                    ind = FUN_0032af18(self, 6);
                } else {
                    s32 delta = FUN_0032af18(self, bits);
                    s32 step = D_003ED268[ind];
                    s64 diff = 0;
                    s32 k = k0;

                    do {
                        if (delta & k)
                            diff += step;
                        k >>= 1;
                        step >>= 1;
                    } while (k);
                    diff += step;
                    if (delta & signmask)
                        vp -= diff;
                    else
                        vp += diff;
                    ind += table[delta & ~signmask];
                    if (ind < 0)
                        ind = 0;
                    else if (ind > 88)
                        ind = 88;
                    if (vp != (s16)vp)
                        vp = vp < 0 ? -0x8000 : 0x7FFF;
                    if (dst)
                        *dst++ = vp;
                }
            }
            self->samples = ns;
            valpred[0] = vp;
            index[0] = ind;
        } else {
            while (n-- > 0) {
                self->samples++;
                if ((self->samples & 0xFFF) == 1) {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        valpred[i] = FUN_0032aeb8(self, 16);
                        if (dst)
                            *dst++ = lo16(&valpred[i]);
                        index[i] = FUN_0032af18(self, 6);
                    }
                } else {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        s32 delta = FUN_0032af18(self, bits);
                        s32 step = D_003ED268[index[i]];
                        s64 diff = 0;
                        s32 k = k0;

                        do {
                            if (delta & k)
                                diff += step;
                            k >>= 1;
                            step >>= 1;
                        } while (k);
                        diff += step;
                        if (delta & signmask)
                            valpred[i] -= diff;
                        else
                            valpred[i] += diff;
                        index[i] += table[delta & ~signmask];
                        if (index[i] < 0)
                            index[i] = 0;
                        else if (index[i] > 88)
                            index[i] = 88;
                        if (valpred[i] != (s16)valpred[i])
                            valpred[i] = valpred[i] < 0 ? -0x8000 : 0x7FFF;
                        if (dst)
                            *dst++ = lo16(&valpred[i]);
                    }
                }
            }
        }
    } else {
        u8 *dst = out;

        if (!stereo) {
            s64 vp = valpred[0];
            s32 ind = index[0];
            s64 ns = self->samples;

            while (n-- > 0) {
                ns++;
                if ((ns & 0xFFF) == 1) {
                    vp = FUN_0032af18(self, 8);
                    if (dst)
                        *dst++ = vp;
                    ind = FUN_0032af18(self, 6);
                } else {
                    s32 delta = FUN_0032af18(self, bits);
                    s32 step = D_003ED268[ind];
                    s64 diff = 0;
                    s32 k = k0;

                    do {
                        if (delta & k)
                            diff += step;
                        k >>= 1;
                        step >>= 1;
                    } while (k);
                    diff += step;
                    if (delta & signmask)
                        vp -= diff;
                    else
                        vp += diff;
                    ind += table[delta & ~signmask];
                    if (ind < 0)
                        ind = 0;
                    else if (ind > 88)
                        ind = 88;
                    if (vp < 0)
                        vp = 0;
                    else if (vp > 0xFF)
                        vp = 0xFF;
                    if (dst)
                        *dst++ = vp;
                }
            }
            self->samples = ns;
            valpred[0] = vp;
            index[0] = ind;
        } else {
            while (n-- > 0) {
                self->samples++;
                if ((self->samples & 0xFFF) == 1) {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        valpred[i] = FUN_0032af18(self, 8);
                        if (dst)
                            *dst++ = lo8(&valpred[i]);
                        index[i] = FUN_0032af18(self, 6);
                    }
                } else {
                    s32 i;

                    for (i = 0; i < 2; i++) {
                        s32 delta = FUN_0032af18(self, bits);
                        s32 step = D_003ED268[index[i]];
                        s64 diff = 0;
                        s32 k = k0;

                        do {
                            if (delta & k)
                                diff += step;
                            k >>= 1;
                            step >>= 1;
                        } while (k);
                        diff += step;
                        if (delta & signmask)
                            valpred[i] -= diff;
                        else
                            valpred[i] += diff;
                        index[i] += table[delta & ~signmask];
                        if (index[i] < 0)
                            index[i] = 0;
                        else if (index[i] > 88)
                            index[i] = 88;
                        if (valpred[i] != (s16)valpred[i])
                            valpred[i] = valpred[i] < 0 ? -0x8000 : 0x7FFF;
                        if (dst)
                            *dst++ = lo8(&valpred[i]);
                    }
                }
            }
        }
    }
}
