/* Começo do desenho do quadro: FRAME/ZBUF/SCISSOR/XYOFFSET do contexto 1 e, se `color` não for 0, limpa a
   tela com 20 faixas de 64 pixels. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

#ifdef __mips__
#define UNCACHED(p) ((u8 *)((__PTRDIFF_TYPE__)(p) | 0x30000000))   /* sem passar pela cache */
#else
#define UNCACHED(p) (p)
#endif

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}

static inline void pkt_open(Pkt *k, u8 *buf)
{
    k->p = buf;
    k->tag = (u64 *)k->p;
    ((u64 *)k->p)[1] = 0;
    k->p += 16;
}

static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

static inline void pkt_end(Pkt *k)
{
    s64 t;

    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
    t = *k->tag;
    if (((t >> 28) & 7) == 1) {
        *k->tag = (t & ~0x70000000) | 0x60000000;
    } else {
        ((u64 *)k->p)[0] = 0x60000000;
        ((u64 *)k->p)[1] = 0;
        k->tag = 0;
        k->p += 16;
    }
}

asm(".extern D_003F72B0, 4");
asm(".extern D_003F72B8, 4");
asm(".extern D_003F72BC, 4");
asm(".extern D_003F72C0, 4");
extern s32 D_003F72B0, D_003F72B8, D_003F72BC, D_003F72C0;
extern s32 D_003FAA6C;
extern void *D_003FAA8C;
extern u8 D_00560F80[];

extern s32 menu_movie_is_playing(void);
extern s32 FUN_0034a828(void *, void *);
extern s32 sceGsSyncPath(s32, s32);

static inline void pkt_rgbaq(Pkt *k, u32 c)
{
    ((u32 *)k->p)[0] = c;
    ((u32 *)k->p)[1] = 0;
    ((u64 *)k->p)[1] = 1;
    k->p += 16;
}

static inline s64 gs_frame(s32 fbp, s32 fbw, s32 psm) { return fbp | (fbw << 16) | (psm << 24); }
static inline s64 gs_zbuf(s32 zbp, s32 psm) { return zbp | (psm << 24); }
static inline s64 gs_scissor_(s32 x0, s32 x1, s32 y0, s32 y1) { return x0 | (x1 << 16) | ((s64)y0 << 32) | ((s64)y1 << 48); }
#define gs_scissor(a, b) gs_scissor_(0, 0x4FF, a, b)

void display_begin_draw(u32 color, s32 full, s32 odd)
{
    Pkt k;
    s32 fb, i;
    s64 xy;

    pkt_open(&k, UNCACHED(D_00560F80));
    pkt_gif(&k);
    fb = D_003FAA6C >> 13;
    pkt_ad(&k, gs_frame(fb, 20, 2), 0x4C);
    pkt_ad(&k, gs_zbuf(fb + 0x8C, 2), 0x4E);
    if (menu_movie_is_playing())
        pkt_ad(&k, (s64)1 << 32, 0x4E);
    pkt_ad(&k, ((s64)0x1BF << 48) | 0x4FF0000, 0x40);
    pkt_ad(&k, ((s64)0x1BF << 48) | 0x4FF0000, 0x41);
    xy = ((s64)D_003F72B0 << 32) | 0x5800;
    pkt_ad(&k, xy, 0x18);
    pkt_ad(&k, xy, 0x19);
    D_003F72B0 = odd ? 0x7208 : 0x7200;
    if (full == 0)
        D_003F72B0 += D_003F72B8 * 16;
    pkt_ad(&k, 1, 0x45);
    pkt_ad(&k, 0, 0x49);
    pkt_ad(&k, 1, 0x46);
    pkt_ad(&k, 1, 0x1A);
    if (color != 0) {
        pkt_rgbaq(&k, color);
        pkt_ad(&k, 0x387F4, 0x47);
        pkt_ad(&k, 6, 0);
        for (i = 0; i < 0x500; i += 0x40) {
            pkt_ad(&k, (i * 16 + 0x5800) | 0x72000000, 5);
            pkt_ad(&k, (i * 16 + 0x5C00) | ((s64)((D_003F72B8 + 0x8E0) * 16) << 16), 5);
        }
    }
    if (full == 0) {
        pkt_ad(&k, gs_scissor(D_003F72BC, D_003F72C0), 0x40);
        pkt_ad(&k, gs_scissor(D_003F72BC, D_003F72C0), 0x41);
    }
    *k.gif |= (s64)(((u64 *)k.p - k.gif) - 2) >> 1;
    pkt_end(&k);
    FUN_0034a828(D_003FAA8C, D_00560F80);
    sceGsSyncPath(0, 0);
}
