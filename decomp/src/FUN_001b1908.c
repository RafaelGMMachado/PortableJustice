/* Thread que descomprime as texturas da fila: monta a paleta e os blocos 8x8 (Huffman + ziguezague) no
   scratchpad, manda os pacotes para o anel de blocos de 4 KB e para quando o tempo do quadro acaba,
   continuando de onde parou. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Clut { u32 w[256]; } Clut;

typedef struct Stream {
    Clut clut;              /* 0x000 */
    u8 next[0x100][8];      /* 0x400: por simbolo anterior, os 8 seguintes mais provaveis */
    s32 ncodes;             /* 0xC00 */
    u16 codes[2];           /* 0xC04 */
} Stream;

typedef union Rel { s32 off; u8 *ptr; s32 *words; union Rel *rel; } Rel;

typedef struct FSprite {
    s16 width;      /* 0x00 */
    char p2[2];
    u16 blocks;     /* 0x04 */
    u16 size;       /* 0x06 */
    u16 flags;      /* 0x08 */
    u16 magic;      /* 0x0A */
    char pC[4];
    Rel data;       /* 0x10 */
    s32 cache;      /* 0x14 */
    s16 vram;       /* 0x18 */
    s16 slot;       /* 0x1A */
    s32 frame;      /* 0x1C: quadro do ultimo uso; -1 ao carregar */
} FSprite;

typedef struct Node {
    FSprite *owner;
    struct Node *next;
} Node;

typedef struct Entry { FSprite *a; s32 b; } Entry;
typedef struct Code { s16 sym; s16 len; } Code;
typedef struct Px { u8 r, g, b, a; } Px;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

asm(".extern D_003F8460, 4");
asm(".extern D_003F8451, 1");
asm(".extern D_003F845C, 1");
asm(".extern D_003F8470, 1");
asm(".extern D_003F8478, 8");
asm(".extern D_003FB0F0, 4");
asm(".extern D_003FB0F4, 4");
asm(".extern D_003FB0F8, 4");
asm(".extern D_003FB0FC, 4");
asm(".extern D_003FB100, 4");
extern struct { s32 v; } D_003F8460;
extern s8 D_003F8451, D_003F845C, D_003F8470;
extern s8 D_003F8478[8];
extern s32 D_003FB0F0, D_003FB0F4, D_003FB0F8, D_003FB0FC, D_003FB100;
extern s32 D_003F7334;
extern struct { s32 v; } D_003F7370;
extern struct { s32 v; } D_003FB11C;
extern FSprite *volatile D_003FB120;
extern volatile s32 D_003FB124;
extern volatile s32 D_003FB128;
extern volatile Entry D_006BC000[];
extern Node D_006B45C0[];
extern u8 D_006B77C0[];

s32 SleepThread(void);
void FUN_001b1490(FSprite *owner, u8 **end, Node ***link, s32 **tag, s32 last);

#define T0_COUNT (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10000000)
#define PTR(a) ((void *)(__PTRDIFF_TYPE__)(a))
#define SPR 0x70000000
#define TAB ((Code *)PTR(0x70003800))
#define USED(k) ((s32)(__PTRDIFF_TYPE__)(k)->p - SPR)

static inline void pkt_ad(Pkt *k, u64 v, s32 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}

static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = (u64)0x10000000 << 32 | 0x8000;
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

static inline void pkt_close(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}

static inline s32 atEnd(void *p)
{
    if (*(s8 *)p == -1)
        return 1;
    return 0;
}

static inline u32 timer(void) { return T0_COUNT; }
static inline u32 limit3(s32 pal, u32 a, u32 b)
{
    if (pal)
        b = a;
    return b;
}

static inline s32 over(u32 lim, u32 now)
{
    if (lim < now)
        return 1;
    return 0;
}

static inline s32 late(u32 a, u32 b)
{
    u32 lim;
    lim = limit3(D_003F7334, a, b);
    a = timer();
    return over(lim, a);
}

static inline s32 late2(u32 a, u32 b)
{
    u32 lim = b, p = a;
    if (D_003F7334)
        lim = p;
    p = timer();
    return over(lim, p);
}

static inline s32 empty(void) { return D_003FB124 == D_003FB128; }
static inline s32 timeUp(u32 a, u32 b)
{
    if (D_003F845C || D_003F8470)
        return 0;
    return late(a, b);
}

static inline s32 *load(s32 **p) { return *p; }

static inline s8 one(void) { return 1; }

void texture_thread_main(void)
{
    Pkt pkt;
    u8 buf[0x100];
    s32 first;
    Node **link;
    s32 *tag;
    u8 (*next)[8];
    u16 *codes;
    s32 *offs;
    s32 busy;
    FSprite *owner;
    s32 *stream;
    s32 *limits;
    Code *tab;

    pkt.p = PTR(SPR);
    next = 0;
    stream = 0;
    limits = 0;
    codes = 0;
    offs = 0;
    busy = 0;
    SleepThread();
    for (;;) {
        s32 i, r;

        while (empty() || D_003F845C || D_003F8470 || late2(0x44F6, 0x2048)) {
            if (empty() || D_003F845C || D_003F8470)
                D_003F8451 = 0;
            SleepThread();
        }
        owner = D_006BC000[D_003FB128].a;
        if (owner == 0 || owner->cache != 0) {
            D_003FB128 = (D_003FB128 + 1) & 0x3F;
            continue;
        }
        if (D_003FB120 == 0) {
            Stream *s;
            s32 n, k, tries, w;

            busy = 0;
            pkt.p = PTR(SPR);
            tries = 0;
            n = (owner->size + 0xFF) / 256 + 4;
            k = D_003F8460.v;
            while (n > 0) {
                FSprite *o;

                while ((o = D_006B45C0[k].owner) != 0 && o->frame > D_003F7370.v - 3) {
                    if (++k >= 0x500)
                        k = 0;
                    if (tries++ >= 0x4FF)
                        goto next;
                }
                if (D_006B45C0[k].owner != 0) {
                    Node *e = &D_006B45C0[(D_006B45C0[k].owner->cache - D_003FB11C.v) >> 12];

                    D_006B45C0[k].owner->cache = 0;
                    while (e != 0) {
                        e->owner = 0;
                        e = e->next;
                    }
                }
                if (++k >= 0x500)
                    k = 0;
                if (tries++ >= 0x4FF)
                    goto next;
                n--;
            }
            D_003F8451 = one();
            tag = &first;
            link = 0;
            stream = load(&owner->data.words);
            pkt_gif(&pkt);
            pkt_ad(&pkt, (u64)0x10000 << 32, 0x50);
            pkt_ad(&pkt, 0, 0x51);
            pkt_ad(&pkt, (u64)0x10 << 32 | 0x10, 0x52);
            pkt_ad(&pkt, 0, 0x53);
            pkt_close(&pkt);
            pkt_ad(&pkt, (u64)0x08000000 << 32 | 0x8040, 0);
            s = PTR(*stream++);
            *(Clut *)pkt.p = s->clut;
            pkt.p += 0x400;
            next = s->next;
            codes = s->codes;
            offs = (s32 *)(codes + s->ncodes);
            limits = offs + 18;
            w = owner->width;
            pkt_gif(&pkt);
            pkt_ad(&pkt, (s64)((w + 0x7F) >> 7) << 48, 0x50);
            pkt_close(&pkt);
            D_003FB120 = owner;
        }
        tab = TAB;
        for (i = 0; i < 256; i++) {
            s32 len, code;

            for (len = 1; len <= 8; len++) {
                code = i >> (8 - len);
                if (limits[len] >= code)
                    break;
            }
            if (len > 8) {
                tab[i].sym = 0;
                tab[i].len = 0;
            } else {
                tab[i].sym = codes[code + offs[len]];
                tab[i].len = len;
            }
        }
        while (!timeUp(0x495C, 0x24AE)) {
            s32 width;

            if (busy == 0) {
                s8 *r = (s8 *)stream;

                if (r[0] == -1)
                    break;
                D_003FB0F0 = r[0];
                D_003FB0F4 = r[1];
                busy = 1;
                D_003FB0F8 = r[2];
                D_003FB0FC = r[3];
                stream++;
                pkt_gif(&pkt);
                pkt_ad(&pkt, (s64)((D_003FB0F8 - D_003FB0F0) * 8 + 8) | (s64)((D_003FB0FC - D_003FB0F4) * 8 + 8) << 32, 0x52);
                pkt_ad(&pkt, (s64)(D_003FB0F0 * 8) << 32 | (s64)(D_003FB0F4 * 8) << 48, 0x51);
                pkt_ad(&pkt, 0, 0x53);
                pkt_close(&pkt);
                {
                    s32 w = (D_003FB0F8 - D_003FB0F0 + 1) * 8;
                    s32 h = D_003FB0FC - D_003FB0F4 + 1;
                    s32 eop = 1;

                    pkt_ad(&pkt, (s64)(h * w * 2) | (u64)eop << 15 | (u64)0x08000000 << 32, 0);
                }
                D_003FB100 = D_003FB0F4;
            }
            width = (D_003FB0F8 - D_003FB0F0 + 1) * 8;
            while (!timeUp(0x44F6, 0x2048)) {
                Px *dst = (Px *)pkt.p;
                s32 x;
                s32 last;

                pkt.p += (D_003FB0F8 - D_003FB0F0 + 1) << 8;
                for (x = 0; x <= D_003FB0F8 - D_003FB0F0; x++) {
                    u16 *bits = PTR(*stream++);
                    s32 pos = 0;
                    s32 prev = 0;
                    s32 k, y, z;

                    for (k = 0; k < 256; k++) {
                        u32 word = bits[pos >> 4] << 16 | bits[(pos >> 4) + 1];
                        s32 sym;
                        s32 n;

                        word <<= pos & 15;
                        word >>= 16;
                        n = tab[word >> 8].len;

                        if (n != 0) {
                            pos += n;
                            sym = tab[word >> 8].sym;
                        } else {
                            s32 len, code;

                            for (len = 9;; len++) {
                                code = word >> (16 - len);
                                if (limits[len] >= code) {
                                    pos += len;
                                    sym = (s16)codes[code + offs[len]];
                                    break;
                                }
                            }
                        }
                        if (sym >= 0x100) {
                            if (sym >= 0x105)
                                sym = next[prev][sym - 0x105];
                            else
                                sym = buf[k + D_003F8478[sym - 0x100]];
                        }
                        buf[k] = sym;
                        prev = sym;
                    }
                    z = 0;
                    for (y = 0; y < 8; y++) {
                        s32 c;

                        for (c = 0; c < 8; c++) {
                            dst[y * width + (x * 8 + c)].r = buf[D_006B77C0[z++]];
                            dst[y * width + (x * 8 + c)].g = buf[D_006B77C0[z++]];
                            dst[y * width + (x * 8 + c)].b = buf[D_006B77C0[z++]];
                            dst[y * width + (x * 8 + c)].a = buf[D_006B77C0[z++]];
                        }
                    }
                }
                last = 0;
                if (D_003FB100 == D_003FB0FC)
                    last = atEnd(stream);
                while (USED(&pkt) > 0x1000)
                    FUN_001b1490(owner, &pkt.p, &link, &tag, last);
                D_003FB100++;
                if (D_003FB100 > D_003FB0FC) {
                    busy = 0;
                    break;
                }
            }
        }
        if (busy == 0 && *(s8 *)stream == -1) {
            while (USED(&pkt) > 0)
                FUN_001b1490(owner, &pkt.p, &link, &tag, 1);
        }
        if (busy == 0 && *(s8 *)stream == -1) {
            owner->cache = first;
            *link = 0;
            D_003FB120 = 0;
        }
    next:;
    }
}
