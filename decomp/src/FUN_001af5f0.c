/* Acrescenta ao pacote um sprite texturizado (pares UV/XYZ).
   Compilada com -O2 -G8, como a FUN_001b0ac8 (linha no function_flags.tsv). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;
} Pkt;

typedef struct {
    s16 w;
    s16 h;
} Img;

extern s32 D_003F7334;
extern s8 D_003F7374;

extern s32 FUN_00147e10(void);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
static inline u64 gs_xyz(s32 x, s32 y, s32 z)
{
    return (u64)x | (u64)y << 16 | (u64)z << 32;
}
static inline s32 gs_uv(s32 u, s32 v)
{
    return u | v << 16;
}

static inline void pkt_scanmsk(Pkt *k, s32 v)
{
    pkt_ad(k, v, 0x22);
}
static inline s32 add(s32 a, s32 b)
{
    return a + b;
}
void sprite_append(Pkt *k, Img *img, s32 x, s32 y, s32 u0, s32 v0, s32 u1, s32 v1)
{
    s32 half;

    if (D_003F7334 != 0) {
        y <<= 4;
        y += 0x7200;
        x <<= 5;
        x += 0x5800;
        {
            pkt_scanmsk(k, (y & 0x10) ? 2 : 3);
            pkt_ad(k, gs_uv(u0 * 16 + 4, v0 * 8 + 4), 3);
            pkt_ad(k, gs_xyz(x, y, 10), 5);
            pkt_ad(k, gs_uv(u1 * 16 + 4, v1 * 8 + 4), 3);
            pkt_ad(k, gs_xyz(x + (img->w << 5), y + (img->h << 4), 10), 5);
            {
                s32 field = (y & 0x10) ? 3 : 2;

                pkt_ad(k, field, 0x22);
            }
            half = (img->h >> 1) << 4;
            pkt_ad(k, gs_uv(u0 * 16 + 4, add(half, v0 * 8)), 3);
            pkt_ad(k, gs_xyz(x, y, 10), 5);
            pkt_ad(k, gs_uv(u1 * 16 + 4, add(half, v1 * 8)), 3);
            pkt_ad(k, gs_xyz(x + (img->w << 5), y + (img->h << 4), 10), 5);
            pkt_ad(k, 0, 0x22);
        }
    } else if (D_003F7374 != 0) {
        s32 off;

        y <<= 4;
        y += 0x7200;
        x <<= 5;
        x += 0x5800;
        if (y & 0x10) {
            if (FUN_00147e10() & 1) {
                y += 0x10;
            } else {
                y -= 0x10;
            }
            off = (FUN_00147e10() & 1) ? (img->h >> 1) << 4 : -4;
        } else {
            off = (FUN_00147e10() & 1) ? 0 : ((img->h >> 1) << 4) - 4;
        }
        pkt_ad(k, gs_uv(u0 * 16 + 4, v0 * 8 + off + 4), 3);
        pkt_ad(k, gs_xyz(x, y, 10), 5);
        pkt_ad(k, gs_uv(u1 * 16 + 4, v1 * 8 + off + 4), 3);
        pkt_ad(k, gs_xyz(x + (img->w << 5), y + (img->h << 4), 10), 5);
    } else {
        pkt_ad(k, gs_uv(u0 * 16 + 8, v0 * 16 + 8), 3);
        y <<= 4;
        y += 0x7200;
        x <<= 4;
        x += 0x6C00;
        pkt_ad(k, gs_xyz(x, y, 10), 5);
        pkt_ad(k, gs_uv(u1 * 16 + 8, v1 * 16 + 8), 3);
        pkt_ad(k, gs_xyz(x + (img->w << 4), y + (img->h << 4), 10), 5);
    }
}
