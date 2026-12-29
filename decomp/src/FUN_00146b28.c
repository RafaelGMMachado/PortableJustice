/* Estado inicial do contexto 2 do GS (FRAME, ZBUF, SCISSOR, ALPHA, TEST, TEX0...) num pacote enviado
   pelo canal GIF. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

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
    k->p += 8;
    *(*(u64 **)&k->p)++ = 0;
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

typedef struct { char p0[0x10]; s32 f10; } DrawEnv;

asm(".extern D_003F728C, 4");
asm(".extern D_003F72A0, 8");
asm(".extern D_003F72A8, 8");
extern s32 D_003F728C;
extern s64 D_003F72A0, D_003F72A8;
extern s32 D_003FAA6C, D_003FAA74;
extern void *D_003FAA8C;
extern DrawEnv D_004D5BB8;
extern u8 D_004D5C00[];

extern s32 FlushCache(s32);
extern s32 FUN_0034a828(void *, void *);
extern s32 sceGsSyncPath(s32, s32);
extern void display_build_redraw_packet(s32);

static inline s64 gs_frame(s32 fbp, s32 fbw, s32 psm) { return (s64)fbp | ((s64)fbw << 16) | ((s64)psm << 24); }
static inline s64 gs_zbuf(s32 zbp, s32 psm) { return zbp | (psm << 24); }
static inline s64 gs_zbuf64(s32 zbp, s32 psm) { return (s64)zbp | ((s64)psm << 24); }
static inline s64 gs_tex0(s32 tbp)
{
    s64 v = tbp | 0x1C008000;
    v |= (s64)7 << 30;
    v |= (s64)1 << 61;
    return v;
}

void gs_init_context2(void)
{
    Pkt k;
    s32 fb, zb;
    u8 *buf = D_004D5C00;

    D_004D5BB8.f10 &= ~0x1FF;
    fb = D_003FAA6C >> 13;
    zb = fb + 0x8C;
    D_003F72A0 = gs_zbuf(zb, 2);
    D_003F72A8 = gs_zbuf(zb, 2) | ((s64)1 << 32);
    pkt_open(&k, buf);
    pkt_gif(&k);
    pkt_ad(&k, gs_frame(fb, 20, 2), 0x4D);
    pkt_ad(&k, gs_zbuf64(zb, 2), 0x4F);
    pkt_ad(&k, ((s64)0x1BF << 48) | 0x4FF0000, 0x40);
    pkt_ad(&k, ((s64)0x1BF << 48) | 0x4FF0000, 0x41);
    pkt_ad(&k, ((s64)0x7200 << 32) | 0x5800, 0x19);
    pkt_ad(&k, 0x2A, 0x43);
    pkt_ad(&k, 0x50013, 0x48);
    pkt_ad(&k, gs_tex0(D_003FAA74 >> 8), 7);
    pkt_ad(&k, 0x61, 0x15);
    pkt_ad(&k, 0, 9);
    *k.gif |= (((u64 *)k.p - k.gif) - 2) >> 1;
    pkt_end(&k);
    FlushCache(0);
    FUN_0034a828(D_003FAA8C, buf);
    sceGsSyncPath(0, 0);
    display_build_redraw_packet(D_003F728C);
}
