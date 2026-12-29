#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_0011a5a8 (FSprite): tratador do DMA que envia as texturas (canal GIF) e os pacotes de desenho (canal VIF1).
 * canal = -1: comeca o quadro; -2: o GS terminou (FINISH); 1: fim do VIF1; 2: fim do GIF.
 * Nomes sao hipoteses. */
asm(".extern D_003F71D8, 4");
asm(".extern D_003F71DC, 4");
asm(".extern D_003F71E0, 1");
asm(".extern D_003F71E1, 1");
asm(".extern D_003F71E4, 4");
asm(".extern D_003F71E8, 4");
asm(".extern D_003F71EC, 1");
asm(".extern D_003F71ED, 1");
asm(".extern D_003F71EE, 1");
asm(".extern D_003F71EF, 1");
asm(".extern D_003F71F0, 1");
asm(".extern D_003F71F1, 1");
asm(".extern D_003FA9D8, 4");
asm(".extern D_003FA9DC, 4");
asm(".extern D_003FA9E0, 4");
asm(".extern D_003FA9E4, 4");
asm(".extern D_003FA9E8, 1");

typedef struct Tex {
    s32 f0;
    u16 qwc;        /* 0x04 */
    u16 tagQwc;     /* 0x06 */
    u16 flags;      /* 0x08 */
    u32 fC;         /* 0x0C: resto do TEX0 */
    s32 upload;     /* 0x10: pacote de envio (endereco do EE) */
    s32 upload2;    /* 0x14 */
    s16 tbp;        /* 0x18: 0 = fora da memoria do GS */
    s16 block;      /* 0x1A */
} Tex;

typedef struct Node {
    s32 addr;       /* 0x0: pacote (endereco do EE) */
    s32 flags;      /* 0x4 */
    Tex *tex;       /* 0x8 */
    struct Node *next; /* 0xC */
} Node;

typedef struct Pkt { u8 *p; u64 *tag; } Pkt;

extern s32 D_003F71D8;
extern s32 D_003F71DC;      /* lista que esta sendo montada (0/1) */
extern s8 D_003F71E0;       /* envio em andamento */
extern s8 D_003F71E1;       /* lista que esta sendo enviada */
extern s32 D_003F71E4;      /* canais ocupados (bit = canal) */
extern s32 D_003F71E8;      /* 2 = lista toda entregue */
extern s8 D_003F71EC;       /* quadro terminado */
extern s8 D_003F71ED;       /* FINISH recebidos */
extern s8 D_003F71EE;       /* FINISH pedidos */
extern s8 D_003F71EF;       /* esperando FINISH para liberar textura */
extern s8 D_003F71F0;       /* tags do GIF ja contados */
extern s8 D_003F71F1;       /* tags do VIF1 ja contados */
extern Node *D_003FA9D8;    /* proxima textura a enviar */
extern struct { Node *p; } D_003FA9DC;    /* ate aqui as texturas estao prontas */
extern Node *D_003FA9E0;    /* proximo pacote a desenhar */
extern Node *D_003FA9E4;    /* proximo pacote a liberar */
extern u8 D_003FA9E8;       /* tipos de tag no envio atual */
extern s32 D_003FAA00;      /* semaforo */
extern s8 D_003FAA08;       /* camada (0 a 7) */
extern s32 D_003FAA0C;
extern s32 D_003FAA10;
extern s32 D_003FAA14;
extern s32 D_003FAA18;
extern Node *D_004D2280[][8];
extern u64 D_004D22C0[];
extern u64 D_004D2340[][256];
extern u64 D_004D3340[][256];

extern void texture_reserve(Tex *t);
extern void FUN_001b33e8(Tex *t);
extern void FUN_001b3410(Tex *t);
extern void FUN_00353bb8(void);
extern void FUN_00353c08(void);
extern s32 SignalSema(s32 id);
extern s32 iSignalSema(s32 id);

#define EE32(a) (*(volatile s32 *)(__PTRDIFF_TYPE__)(a))
#define GS64(a) (*(volatile u64 *)(__PTRDIFF_TYPE__)(a))
#define D1_CHCR EE32(0x10009000)
#define D1_MADR EE32(0x10009010)
#define D1_TADR EE32(0x10009030)
#define D1_ASR0 EE32(0x10009040)
#define D2_CHCR EE32(0x1000A000)
#define D2_TADR EE32(0x1000A030)
#define D2_ASR0 EE32(0x1000A040)
#define GS_CSR GS64(0x12001000)
#define ADDR(p) ((s32)(__PTRDIFF_TYPE__)(p))
/* mesmo endereco, sem cache */
#define UNC16(a, off) (*(u16 *)(__PTRDIFF_TYPE__)(((a) | 0x20000000) + (off)))
#define UNC64(a, off) (*(u64 *)(__PTRDIFF_TYPE__)(((a) | 0x20000000) + (off)))

/* sync + ei: religa as interrupcoes do EE; sem equivalente em C fora do PS2. */
static inline void enable_interrupts(void)
{
#ifdef __mips__
    asm volatile("sync");
    asm volatile("ei");
#endif
}
static inline void sync(void)
{
#ifdef __mips__
    asm volatile("sync");
#endif
}

static inline void pkt_tag(Pkt *k, u64 v)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = 0;
    k->tag = 0;
    k->p += 16;
}
static inline void pkt_ref(Pkt *k, u64 v)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = 0;
    k->tag = (u64 *)k->p;
    k->p += 16;
}

s32 dma_on_channel_done(s32 canal)
{
    Pkt pkt;

    if (!D_003F71E0 && canal != -1) {
        enable_interrupts();
        return 1;
    }
    if (canal == -2) {
        if (D_003F71E8 & 2)
            D_003F71ED++;
        else
            D_003F71EF = 0;
        GS_CSR = 2;
    }
    if (canal == -1) {
        D_003F71E0 = 1;
        D_003FAA08 = 0;
        D_003F71E1 = D_003F71DC == 0;
        D_003FA9DC.p = D_003FA9D8 = D_003FA9E0 = D_003FA9E4 = D_004D2280[D_003F71E1][0]->next;
        D_003F71EE = 0;
        D_003F71EC = 0;
        D_003F71E4 = 0;
        D_003F71E8 = 0;
        if (!D_003FA9DC.p)
            D_003F71E8 = 2;
        D_003F71ED = 0;
    }
    while (D_003F71E8 == 2 && D_003F71ED == D_003F71EE && ++D_003FAA08 < 8) {
        D_003FA9DC.p = D_003FA9D8 = D_003FA9E0 = D_003FA9E4 = D_004D2280[D_003F71E1][D_003FAA08]->next;
        D_003F71E8 = 0;
        if (!D_003FA9DC.p)
            D_003F71E8 = 2;
        D_003F71EE = 0;
        D_003F71ED = 0;
        while (D_003FA9D8) {
            if (D_003FA9D8->tex) {
                if (!D_003FA9D8->tex->tbp)
                    break;
                FUN_001b3410(D_003FA9D8->tex);
            }
            D_003FA9D8 = D_003FA9D8->next;
        }
        D_003FA9DC.p = D_003FA9D8;
    }
    D_003F71E4 &= ~(1 << canal);

    if (D_003F71E4 & 4) {
        s32 i;
        s32 n = 0;
        s32 gif;

        if (!(D_003FA9E8 & 2)) {
            n = (D2_ASR0 - ADDR(D_004D2340) - (D_003FAA0C ^ 1) * 0x800) >> 4;
            n--;
        }
        gif = !(D_003FA9E8 & 1);
        if (gif) {
            n = (D2_TADR - ADDR(D_004D2340) - (D_003FAA0C ^ 1) * 0x800) >> 4;
            n--;
        }
        if (n > 0 && n < 16) {
            for (i = n - D_003F71F0; i > 0; i--)
                D_003FA9DC.p = D_003FA9DC.p->next;
            D_003F71F0 = n;
        }
    }
    if (D_003F71E4 & 2) {
        s32 i;
        s32 n = (D1_ASR0 - ADDR(D_004D3340) - (D_003FAA10 ^ 1) * 0x800) >> 4;

        n--;
        if (n > 0 && n < 16) {
            for (i = n - D_003F71F1; D_003FA9E4 != D_003FA9E0 && i > 0; i--) {
                if (D_003FA9E4->tex)
                    FUN_001b33e8(D_003FA9E4->tex);
                D_003FA9E4 = D_003FA9E4->next;
            }
            D_003F71F1 = n;
        }
    }
    if (canal == 1) {
        while (D_003FA9E4 != D_003FA9E0) {
            if (D_003FA9E4->tex)
                FUN_001b33e8(D_003FA9E4->tex);
            D_003FA9E4 = D_003FA9E4->next;
        }
    }
    if (canal == 2)
        D_003FA9DC.p = D_003FA9D8;
    if (D_003F71EF) {
        enable_interrupts();
        return 1;
    }

    if (!(D_003F71E4 & 4)) {
        s32 start = ADDR(&D_004D2340[D_003FAA0C][D_003FAA14]) | 0x30000000;
        s32 total = 0;
        s32 i;

        pkt.p = (u8 *)(__PTRDIFF_TYPE__)start;
        D_003FA9E8 = 0;
        i = 0;
        while (D_003FA9D8) {
            Tex *t = D_003FA9D8->tex;

            if (!t) {
                if (start == ADDR(pkt.p))
                    D_003FA9DC.p = D_003FA9D8->next;
            } else if (t->tbp) {
                FUN_001b3410(t);
                if (start == ADDR(pkt.p))
                    D_003FA9DC.p = D_003FA9D8->next;
            } else {
                texture_reserve(t);
                if (!t->tbp) {
                    if (i == 0 && !(D_003F71E4 & 2) && D_003FA9E0 == D_003FA9DC.p) {
                        D_003F71EF = 1;
                        D1_TADR = ADDR(D_004D22C0);
                        sync();
                        D1_CHCR = 0x145;
                        D_003F71E4 |= 2;
                    }
                    break;
                }
                FUN_001b3410(t);
                if (t->upload2) {
                    UNC16(t->upload2, 0x24) = t->tbp;
                    UNC16(t->upload2, 0x484) = t->tbp + 4;
                    pkt_tag(&pkt, (s64)t->upload2 << 32 | 0x50000000 | (i << 16));
                    D_003FA9E8 |= 1;
                } else {
                    UNC16(t->upload, 0x14) = t->tbp;
                    if (t->flags & 4)
                        UNC16(t->upload, 0x474) = t->tbp + 4;
                    else if (t->flags & 0x2000)
                        UNC16(t->upload, 0xB4) = t->tbp + 4;
                    pkt_ref(&pkt, (s64)t->upload << 32 | (i << 16 | 0x30000000) | t->tagQwc);
                    D_003FA9E8 |= 2;
                }
                total += t->qwc;
                if (D_003F71D8 && total > 1000) {
                    D_003FA9D8 = D_003FA9D8->next;
                    break;
                }
            }
            i++;
            D_003FA9D8 = D_003FA9D8->next;
        }
        if (start != ADDR(pkt.p)) {
            pkt_tag(&pkt, 0x70000000);
            D2_TADR = start & 0xFFFFFFF;
            sync();
            D2_CHCR = 0x105;
            D_003F71F0 = 0;
            D_003FAA0C ^= 1;
            D_003F71E4 |= 4;
        }
    }

    if (~(D_003F71E4 | D_003F71E8) & 2) {
        s32 start;
        s32 i;

        if (!D_003FA9E4) {
            D_003F71EE++;
            D1_TADR = ADDR(D_004D22C0);
            sync();
            D1_CHCR = 0x145;
            D_003F71E8 |= 2;
            D_003F71E4 |= 2;
        }
        start = ADDR(&D_004D3340[D_003FAA10][D_003FAA18]) | 0x30000000;
        pkt.p = (u8 *)(__PTRDIFF_TYPE__)start;
        for (i = 0; D_003FA9E0 != D_003FA9DC.p && i < 6; i++) {
            Node *e = D_003FA9E0;
            Tex *t = e->tex;

            if (t) {
                u64 v;

                if (e->flags & 0x14) {
                    if (e->flags & 4) {
                        UNC64(e->addr, 0x40) |= (s64)t->tbp << 32;
                        v = (s64)t->tbp | (u64)t->fC << 14;
                    } else {
                        s32 b = (t->tbp + 0x1F) >> 5;

                        UNC16(e->addr, 0x40) = b;
                        v = (s64)b << 5 | (u64)t->fC << 14;
                    }
                } else
                    v = (s64)(t->tbp + 4) | (u64)t->fC << 14 | (s64)t->tbp << 37 | (u64)1 << 62;
                UNC64(e->addr, 0x30) = v;
            }
            pkt_tag(&pkt, (s64)D_003FA9E0->addr << 32 | 0x50000000);
            D_003FA9E0 = D_003FA9E0->next;
        }
        if (start != ADDR(pkt.p)) {
            pkt_tag(&pkt, 0x70000000);
            D1_TADR = start & 0xFFFFFFF;
            sync();
            D1_CHCR = 0x145;
            D_003F71F1 = 0;
            D_003FAA10 ^= 1;
            D_003F71E4 |= 2;
        }
    }

    if (D_003FAA08 >= 8 && !D_003F71E4 && !D_003F71EC) {
        D_003F71E0 = 0;
        D_003F71EC = 1;
        if (canal == -1) {
            FUN_00353c08();
            SignalSema(D_003FAA00);
            FUN_00353bb8();
        } else
            iSignalSema(D_003FAA00);
    }
    enable_interrupts();
    return 1;
}
