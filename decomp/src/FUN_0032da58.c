#include "../include/common.h"

typedef struct Reader {
    char pad00[8];
    /* 0x08 */ void *movie;
    char pad0C[0x20];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x28];
    /* 0x60 */ s64 start;
    /* 0x68 */ s64 body;
    /* 0x70 */ s64 end;
    /* 0x78 */ s64 length;
    char pad80[0x430];
    /* 0x4B0 */ s32 soundFormat;
    /* 0x4B4 */ s32 soundRate;
    /* 0x4B8 */ s32 soundSize;
    /* 0x4BC */ s32 soundType;
    /* 0x4C0 */ s32 soundCount;
    /* 0x4C4 */ u8 *tables;
    /* 0x4C8 */ s32 tablesSize;
} Reader;

extern void FUN_0032aea8(Reader *self);

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

extern void FUN_0032da50(Reader *self, u8 *data, s32 size, s32 samples);
extern const s32 D_003AA4D0[4];         /* versão */
extern const s32 D_003AA4E0[4];         /* frequência */
extern const s32 D_003AA4F0[2][3][16];  /* taxa de bits */

/* Percorre os quadros MP3 de um bloco de som. */
void FUN_0032da58(Reader *self, s32 size)
{
    u8 h[4];
    s32 i;

    if (size <= 0)
        return;
    for (;;) {
        s32 ver, stereo, layer, pad, freq, rate, samples, n;
        u32 b1, b2;
        u32 c1, c2;

        for (i = 0; i < 4; i++) {
            FUN_0032aea8(self);
            h[i] = rd8(self);
        }
        /* volatile: mantém a cópia dos dois bytes em registradores próprios */
        c1 = ((volatile u8 *)h)[1];
        b1 = c1 & 0xFF;
        c2 = ((volatile u8 *)h)[2];
        b2 = c2 & 0xFF;
        ver = D_003AA4D0[(b1 >> 3) & 3];
        layer = 3 - ((b1 >> 1) & 3);
        stereo = (h[3] >> 6) != 3;
        pad = (b2 >> 1) & 1;
        if (h[0] != 0xFF || b1 < 0xE0 || ver == 3 || layer != 2)
            return;
        freq = D_003AA4E0[(b2 >> 2) & 3] >> ver;
        rate = D_003AA4F0[ver ? 1 : 0][layer][b2 >> 4] * 1000;
        if (freq == 0 || rate == 0)
            return;
        samples = 576 << stereo;
        if (ver == 0) {
            asm("");
            samples <<= 1;
        }
        n = rate * (ver ? 72 : 144) / freq + pad - 4;
        FUN_0032da50(self, self->data + (s32)self->pos, n, samples);
        if ((u64)(n + self->pos) >= (u64)self->end)
            return;
        self->pos += n;
    }
}
