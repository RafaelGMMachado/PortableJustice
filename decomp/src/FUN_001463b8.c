#include "../include/function_names.h"
#include "../include/common.h"

/* Monta o pacote DMA/GIF fixo que redesenha a tela em faixas de 64x64 (textura = quadro anterior).
 * Metodos inline = classe de pacote do g++ (os mesmos da FUN_0018cfc0). Nomes sao hipoteses. */
typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

extern u8 D_0055E780[];
extern s32 D_003FAA6C;
extern u8 *D_003FAA98;
extern u8 *D_003FAA9C;
extern u8 *D_003FAAA0;
extern void FlushCache(s32 mode);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

static inline void pkt_rgbaq(Pkt *k, u32 c, s32 q)
{
    ((u32 *)k->p)[0] = c;
    ((s32 *)k->p)[1] = q;
    ((u64 *)k->p)[1] = 1;
    k->p += 16;
}
static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    ((u64 *)k->p)[1] = 0;
    k->p += 16;
}
static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = (u64)0x8000 << 45 | 0x8000;
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
/* o ultimo tag CNT vira RET; se nao for CNT, acrescenta um RET vazio */
static inline void pkt_ret(Pkt *k)
{
    if ((((s64)*k->tag >> 28) & 7) == 1) {
        *k->tag = (*k->tag & ~0x70000000) | 0x60000000;
    } else {
        ((u64 *)k->p)[0] = 0x60000000;
        ((u64 *)k->p)[1] = 0;
        k->tag = 0;
        k->p += 16;
    }
}

static inline s32 gx(s32 x) { return x * 8 + 0x6C00; }
static inline s32 uv(s32 u, s32 v) { return u | v << 16; }
static inline u64 xyz(s32 x, s32 y, s32 z) { return (s64)x | (s64)y << 16 | (s64)z << 32; }
static inline u64 tex0(s32 tbp, s32 tbw, s32 psm, s32 tw, s32 th, s32 tfx, s32 cld)
{
    return (s64)(tbp | tbw << 14 | psm << 20 | tw << 26) | (s64)th << 30 | (s64)tfx << 35 | (s64)cld << 61;
}

void display_build_redraw_packet(s32 full)
{
    Pkt pkt;
    u64 sc;
    s32 y, y2;

    pkt.p = D_0055E780;
    pkt_begin(&pkt);
    pkt_gif(&pkt);
    AD(0, 0x45);
    D_003FAA9C = pkt.p;
    AD(0x10A0000, 0x4C);
    if (full) {
        AD((u64)447 << 48 | 639 << 16, 0x40);
        AD((u64)447 << 48 | 639 << 16, 0x41);
    } else {
        AD((u64)223 << 48 | 639 << 16, 0x40);
        AD((u64)223 << 48 | 639 << 16, 0x41);
    }
    AD((u64)0x7900 << 32 | 0x6C00, 0x18);
    AD(0x61, 0x14);
    AD(0x31001, 0x47);
    D_003FAA98 = pkt.p;
    pkt_rgbaq(&pkt, 0x80808080, 0);
    AD(0x156, 0);
    D_003FAAA0 = pkt.p + 4;
    AD((u64)0x80 << 32 | 0x64, 0x42);
    AD(0, 0x3F);
    AD(tex0(D_003FAA6C >> 8, 20, 2, 10, 10, 2, 1), 6);
    for (y = 0; y < 448; y += 64) {
        s32 x = 0;

        do {
            s32 x2 = x + 64;
            s32 u = x * 16 + 16;
            s32 u2 = x2 * 16 + 16;

            if (full) {
                AD(uv(u, y * 16 + 16), 3);
                AD(xyz(gx(x), y * 16 + 0x7900, 10), 5);
                AD(uv(u2, (y + 64) * 16 + 16), 3);
                AD(xyz(gx(x2), (y + 64) * 16 + 0x7900, 10), 5);
            } else {
                AD(uv(u, y * 16 + 16), 3);
                AD(xyz(gx(x), y * 8 + 0x7900, 10), 5);
                AD(uv(u2, (y + 64) * 16 + 16), 3);
                AD(xyz(gx(x2), (y + 64) * 8 + 0x7900, 10), 5);
            }
            x = x2;
        } while (x < 640);
    }
    AD(tex0((D_003FAA6C >> 8) + 0x140, 20, 2, 10, 10, 2, 1), 6);
    for (y2 = 0; y2 < 448; y2 += 64) {
        s32 x = 0;

        do {
            s32 x2 = x + 64;
            s32 u = x * 16 + 16;
            s32 u2 = x2 * 16 + 16;

            if (full) {
                AD(uv(u, y2 * 16 + 16), 3);
                AD(xyz(gx(x) + 0x1400, y2 * 16 + 0x7900, 10), 5);
                AD(uv(u2, (y2 + 64) * 16 + 16), 3);
                AD(xyz(gx(x2) + 0x1400, (y2 + 64) * 16 + 0x7900, 10), 5);
            } else {
                AD(uv(u, y2 * 16 + 16), 3);
                AD(xyz(gx(x) + 0x1400, y2 * 8 + 0x7900, 10), 5);
                AD(uv(u2, (y2 + 64) * 16 + 16), 3);
                AD(xyz(gx(x2) + 0x1400, (y2 + 64) * 8 + 0x7900, 10), 5);
            }
            x = x2;
        } while (x < 640);
    }
    AD(1, 0x45);
    AD(0x3131757531317575L, 0x44);
    pkt_gifend(&pkt);
    pkt_close(&pkt);
    pkt_ret(&pkt);
    FlushCache(0);
}
