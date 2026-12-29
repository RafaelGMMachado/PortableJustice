/* Prepara a lista de DMA: monta o pacote GIF fixo (FINISH) em D_004D22C0, abre os canais 0/1/2, zera a
   tabela de cadeias do quadro, cria o semáforo e liga as interrupções. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;
typedef struct { s32 count, max_count, init_count, wait_threads; u32 attr, option; } Sema;
typedef struct E { s32 a, b, c, d; } E;

#define EE32(a) (*(volatile u32 *)(__PTRDIFF_TYPE__)(a))
#define GS64(a) (*(volatile u64 *)(__PTRDIFF_TYPE__)(a))
#define GS_IMR   GS64(0x12001010)
#define GIF_MODE EE32(0x10003010)

asm(".extern D_003F71DC, 4");
asm(".extern D_003FAA00, 4");
asm(".extern D_003FAA20, 4");
asm(".extern D_003FAA24, 4");
extern s32 D_003F71DC;
extern s32 *D_003FA9F4, *D_003FA9F8, *D_003FA9FC;
extern s32 D_003FAA00, D_003FAA04, D_003FAA20, D_003FAA24;
extern E D_004C2280[][2048];
extern E *D_004D2280[][8];
extern u8 D_004D22C0[];

extern s32 *FUN_0034a540(s32);
extern s32 FlushCache(s32);
extern void *lib_memset(void *, s32, s32);
extern s32 CreateSema(Sema *);
extern s32 AddDmacHandler(s32, s32 (*)(s32), s32);
extern s32 AddIntcHandler(s32, s32 (*)(s32), s32);
extern s32 FUN_0034ee88(s32), FUN_0034edb8(s32);
extern s32 dma_on_channel_done(s32), FUN_0011af28(s32);

static inline void pkt_u32(Pkt *k, u32 x)
{
    u32 *q = (u32 *)k->p;
    *q++ = x;
    k->p = (u8 *)q;
}

void dma_list_init(void)
{
    Sema sema;
    Pkt k;
    s32 i;

    k.p = D_004D22C0;
    k.tag = (u64 *)k.p;
    k.p += 8;
    pkt_u32(&k, 0x11000000);
    pkt_u32(&k, 0x50000002);
    pkt_u32(&k, 0x8001);
    pkt_u32(&k, 0x10000000);
    pkt_u32(&k, 0xE);
    pkt_u32(&k, 0);
    pkt_u32(&k, 0);
    pkt_u32(&k, 2);
    pkt_u32(&k, 0x61);
    pkt_u32(&k, 0);
    {
        u8 *q = k.p;
        while ((q - (u8 *)0) & 0xF)
            *q++ = 0;
        k.p = q;
    }
    *k.tag = ((((u64 *)k.p - k.tag) - 2) >> 1) | 0x10000000;
    {
        s32 *c = FUN_0034a540(0);
        D_003FA9F8 = c;
        *c |= 0x40;
        FlushCache(0);
    }
    {
        s32 *c = FUN_0034a540(1);
        D_003FA9FC = c;
        *c |= 0x40;
        FlushCache(0);
    }
    {
        s32 *c = FUN_0034a540(2);
        D_003FA9F4 = c;
        *c &= ~0x40;
        FlushCache(0);
    }
    D_003F71DC = 1;
    D_003FAA04 = 0;
    i = 0;
    do {
        s32 c = D_003FAA04;
        E *e;

        e = &D_004C2280[D_003F71DC][c];
        D_004D2280[D_003F71DC][i] = e;
        c++;
        D_003FAA04 = c;
        e->d = 0;
        i++;
    } while (i < 8);
    lib_memset(&sema, 0, sizeof(sema));
    sema.max_count = 100000;
    sema.init_count = 0;
    D_003FAA00 = CreateSema(&sema);
    D_003FAA20 = AddDmacHandler(1, dma_on_channel_done, 0);
    FUN_0034ee88(1);
    D_003FAA24 = AddDmacHandler(2, dma_on_channel_done, 0);
    FUN_0034ee88(2);
    AddIntcHandler(0, FUN_0011af28, 0);
    FUN_0034edb8(0);
    GS_IMR = 0x7D00;
    GIF_MODE = 4;
}
