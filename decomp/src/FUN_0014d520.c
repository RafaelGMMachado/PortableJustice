/* FUN_0014d520: abre o pacote de desenho de texto (DMA/VIF/GIF) em D_00572860 e guarda os pontos que a
 * FUN_0014da78 completa no fim. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

asm(".extern D_003F73F8, 4");
extern Pkt D_00572860;
extern u8 *D_003FAA68;
extern s32 D_003F73F8;
extern s32 D_003FAAF8;
extern void *D_003FAAFC;
extern s16 *D_003FAB00;
extern u16 *D_003FAB04;
extern s32 D_003FAB08;
extern s32 D_003FAB0C;
extern s32 D_003FAB10;
extern s32 D_003FAB14;
extern s32 D_003FAB18;

static inline void pkt_init(Pkt *k, u8 *p)
{
    k->p = p;
}
static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
}
static inline void pkt_u32(Pkt *k, u32 x)
{
    *(*(u32 **)&k->p)++ = x;
}
static inline void pkt_alignC(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0xC)
        *q++ = 0;
    k->p = q;
}
static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = (u64)0x10000000 << 32;
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
static inline void pkt_rgbaq(Pkt *k, u32 c, u32 q)
{
    ((u32 *)k->p)[0] = c;
    ((u32 *)k->p)[1] = q;
    ((u64 *)k->p)[1] = 1;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}

void text_batch_begin(void *font, s32 arg1, s32 color, s32 arg3)
{
    Pkt pkt;
    u8 *start;

    pkt_init(&pkt, D_003FAA68);
    D_003FAAFC = font;
    D_00572860 = pkt;
    D_003FAB10 = 100000;
    D_003F73F8 = arg3;
    D_003FAB18 = arg1;
    D_003FAB08 = 0;
    D_003FAAF8 = color;

    pkt_begin(&D_00572860);
    pkt_u32(&D_00572860, 0x11000000);
    pkt_alignC(&D_00572860);
    D_003FAB00 = (s16 *)D_00572860.p;
    pkt_u32(&D_00572860, 0x50000000);
    start = D_00572860.p;
    pkt_gif(&D_00572860);
    pkt_ad(&D_00572860, 0, 0x3F);
    pkt_ad(&D_00572860, 0, 6);
    pkt_ad(&D_00572860, 1, 0x14);
    pkt_rgbaq(&D_00572860, color, 0);
    pkt_ad(&D_00572860, 0x44, 0x42);
    pkt_ad(&D_00572860, 0x156, 0);
    pkt_ad(&D_00572860, 0x3001D, 0x47);
    pkt_gifend(&D_00572860);
    D_003FAB04 = (u16 *)D_00572860.p;
    ((u64 *)D_00572860.p)[0] = (u64)0x24000000 << 32 | 0x8000;
    ((u64 *)D_00572860.p)[1] = 0x53;
    D_003FAB14 = 0;
    D_00572860.p += 16;
    D_003FAB0C = (D_00572860.p - start) >> 4;
}
