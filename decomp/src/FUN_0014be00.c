/* FUN_0014be00: desenha o chão. Monta o pacote do VU1 (programa vu1floor.bin e tabela de recortes da textura),
 * percorre a grade de 30x30 blocos dividindo-a ao meio e recortando pela câmera, envia com FUN_0011a3e0 e,
 * se há ladrilhos demais apagando, some aos poucos com um do bloco mais cheio (hipótese).
 * Métodos inline = classe de pacote do g++ (os mesmos de FUN_00177ac8). */
#include "../include/function_names.h"
asm(".extern D_003F73E0, 1");
asm(".extern D_003F73D8, 4");
asm(".extern D_003F73DC, 4");
asm(".extern D_003F73F0, 4");
asm(".extern D_003F7360, 4");
asm(".extern D_003FAAE0, 4");
#include "../include/common.h"

typedef struct Pkt {
    union { u8 *p; u32 *w; f32 *f; s16 *h; } c; /* 0x0: cursor */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Ent { char *name; s32 addr; s32 size; } Ent;
typedef struct Box { f32 x[2]; f32 y[2]; f32 z[2]; } Box;
typedef struct Node { s32 mask; s8 x0[1]; s8 y0[1]; s8 x1[1]; s8 y1[1]; } Node; /* blocos a visitar; vetores de 1: ordem das gravações do literal */
typedef struct Vert { s16 x, y, z, w; } Vert;
typedef struct Quad { Vert v[4]; } Quad;
typedef struct Tile {           /* bloco do chão */
    Quad q[31];
    u8 p3E0[0x14];
    s16 z0, z1;                 /* 0x3F4 */
    s32 n;                      /* 0x3F8 */
    s32 fading;                 /* 0x3FC */
} Tile;
typedef struct Wave { s8 type; s8 p1[3]; s16 *out; s16 ang; s16 pA; f32 amp; f32 end; } Wave; /* 0x14 */

extern s8 D_003F73E0;
extern s32 D_003F73D8;
extern Tile *D_003F73DC;
extern s32 D_003F73F0;
extern s32 D_003F7360;
extern s32 D_003FAAE0;
extern u8 *D_003FAA68;
extern s64 D_003F72A0;
extern s64 D_003F72A8;
extern char D_003F73E8[];
extern char D_003CBBE8[];
extern char D_003CBC28[];
extern char D_003CBC38[];
extern char D_00561900[];
extern Wave D_00561910[];
extern Tile *D_00571A50[][30];
extern f32 D_006BC870[];
extern const f32 D_006BC8F8[];

extern s32 game_is_paused(void);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s32);
extern s32 *lump_get(char *);
extern Ent *lump_find_entry(s32 *, char *, s32);
extern s32 FUN_001b84e8(Box *, s32);
extern void FUN_00177078(char *, char *, char *);
extern s32 FUN_00177090(void *);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->c.p)[0] = v;
    ((u64 *)k->c.p)[1] = r;
    k->c.p += 16;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

static inline void pkt_u32(Pkt *k, u32 x)
{
    *k->c.w++ = x;
}
#define pkt_mscal(k, a) pkt_u32(k, (a) | 0x14000000)
static inline void pkt_f32(Pkt *k, f32 x)
{
    *k->c.f++ = x;
}
#define pkt_i4(k, x, y, z, w) { pkt_u32(k, x); pkt_u32(k, y); pkt_u32(k, z); pkt_u32(k, w); }
static inline void pkt_rgbaq(Pkt *k, u32 c, f32 q)
{
    *(u32 *)k->c.p = c;
    ((f32 *)k->c.p)[1] = q;
    ((u64 *)k->c.p)[1] = 1;
    k->c.p += 16;
}

static inline void pkt_alignC(Pkt *k)
{
    u8 *q = k->c.p;
    while (((q - (u8 *)0) & 0xF) != 0xC)
        *q++ = 0;
    k->c.p = q;
}
static inline void pkt_align0(Pkt *k)
{
    u8 *q = k->c.p;
    while (((q - (u8 *)0) & 0xF) != 0)
        *q++ = 0;
    k->c.p = q;
}

static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->c.p;
    k->c.p += 8;
}
static inline void pkt_gif(Pkt *k)
{
    k->vif = (u32 *)k->c.p;
    pkt_u32(k, 0x50000000);
    ((u64 *)k->c.p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->c.p)[1] = 0xE;
    k->gif = (u64 *)k->c.p;
    k->c.p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->c.p - k->gif) - 2) >> 1;
    { u8 *e = k->c.p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->c.p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_finish(Pkt *k)
{
    s64 t = *k->tag;
    if (((t >> 28) & 7) == 1) {
        *k->tag = (t & ~0x70000000) | 0x60000000;
    } else {
        pkt_ad(k, 0x60000000, 0);
        k->tag = 0;
    }
}
static inline u32 vif_unpack(s32 addr, s32 num)
{
    u32 v = addr | num << 16;
    v |= 0x1000000;
    v |= 0xC000000;
    v |= 0x60000000;
    return v;
}
static inline void pkt_s16(Pkt *k, s16 x) { *k->c.h++ = x; }
#define pkt_s4(k, x, y, z, w) { pkt_s16(k, x); pkt_s16(k, y); pkt_s16(k, z); pkt_s16(k, w); }
static inline void node_set(Node *n, s32 mask, s32 x0, s32 y0, s32 x1, s32 y1)
{
    n->mask = mask;
    n->x0[0] = x0;
    n->y0[0] = y0;
    n->x1[0] = x1;
    n->y1[0] = y1;
}

static inline void dec(s32 *n) { (*n)--; }
static inline void quad_pull(Quad *q) { q[0] = q[1]; }
static inline void fade(s16 *w, s32 i) 
{
    w += i * 16;
    *w -= 4;
}
#define ALL_IN 0x803F
#define EDGE0(i) ((f32)(((i) << 9) - 7716))
#define EDGE1(i) ((f32)(((i) << 9) - 7132))

void task_drawFloorSprites(void)
{
    Pkt pkt;
    Node stack[32];
    Box arg;
    Box b1;
    s32 total, most;
    Tile *full;
    s32 n;
    s32 dbl;

    if (!D_003F73E0 || !D_003F73D8) return;
    total = 0;
    most = 0;
    full = 0;
    if (!game_is_paused()) {
        s32 i;
        for (i = 0; i < 16; i++) {
            if (D_00561910[i].out) {
                f32 amp = D_00561910[i].amp;
                amp += D_00561910[i].type == 2 ? 0.05f : 0.2f;
                D_00561910[i].out[0] = (s16)(s32)(FUN_00142c98(D_00561910[i].ang) * amp * 4.0f);
                D_00561910[i].out[1] = (s16)(s32)(FUN_00142d50(D_00561910[i].ang) * amp * 4.0f);
                D_00561910[i].amp = amp;
                if (amp >= D_00561910[i].end) D_00561910[i].out = 0;
            }
        }
    }
    pkt.c.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0, 6);
    AD(0x61, 0x14);
    AD(D_003F72A8, 0x4E);
    AD(0x5001D, 0x47);
    AD(0x44, 0x42);
    pkt_rgbaq(&pkt, 0x80808080, 0.0f);
    pkt_gifend(&pkt);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    n = 1;
    dbl = 0;
    {
        Ent *e = lump_find_entry(lump_get(D_003F73E8), D_003CBBE8, 1);
        s32 qwc;
        s32 base;
        qwc = (e->size + 15) >> 4;
        *(u64 *)pkt.c.p = (u64)e->addr << 32 | (qwc | 0x30000000);
        qwc *= 16;
        base = (0x4000 - qwc) >> 3;
        pkt_begin(&pkt);
        pkt_u32(&pkt, 0);
        pkt_u32(&pkt, base | qwc << 13 | 0x4A000000);
        node_set(&stack[0], 0x8000, 0, 0, 29, 29);
        pkt_begin(&pkt);
        pkt_u32(&pkt, 0x6C0503C0);
        pkt_f32(&pkt, D_006BC870[0]);
        pkt_f32(&pkt, D_006BC870[1]);
        pkt_f32(&pkt, D_006BC870[2]);
        pkt_f32(&pkt, D_006BC870[3]);
        pkt_f32(&pkt, D_006BC870[4]);
        pkt_f32(&pkt, D_006BC870[5]);
        pkt_f32(&pkt, D_006BC870[6]);
        pkt_f32(&pkt, D_006BC870[7]);
        pkt_f32(&pkt, D_006BC870[8]);
        pkt_f32(&pkt, D_006BC870[9]);
        pkt_f32(&pkt, D_006BC870[10]);
        pkt_f32(&pkt, D_006BC870[11]);
        pkt_f32(&pkt, D_006BC870[12]);
        pkt_f32(&pkt, D_006BC870[13]);
        pkt_f32(&pkt, D_006BC870[14]);
        pkt_f32(&pkt, D_006BC870[15]);
        pkt_i4(&pkt, 0x8000, 0x90AA4000, 0x34343431, 4);
        pkt_u32(&pkt, 0x653003C5);
        pkt_s4(&pkt, 0x10, 0x10, 0x400, 0x400);
        pkt_s4(&pkt, 0x410, 0x10, 0x800, 0x400);
        pkt_s4(&pkt, 0x810, 0x10, 0xC00, 0x400);
        pkt_s4(&pkt, 0xC10, 0x10, 0x1000, 0x400);
        pkt_s4(&pkt, 0x10, 0x410, 0x400, 0x800);
        pkt_s4(&pkt, 0x418, 0x418, 0x7F8, 0x7F8);
        pkt_s4(&pkt, 0x810, 0x410, 0xC00, 0x800);
        pkt_s4(&pkt, 0xC10, 0x410, 0x1000, 0x800);
        pkt_s4(&pkt, 0x10, 0x810, 0x600, 0xE00);
        pkt_s4(&pkt, 0x610, 0x810, 0xC00, 0xE00);
        pkt_s4(&pkt, 0xC10, 0x810, 0xE00, 0xA00);
        pkt_s4(&pkt, 0xE10, 0x810, 0x1000, 0xA00);
        pkt_s4(&pkt, 0xC10, 0xA08, 0xE00, 0xC00);
        pkt_s4(&pkt, 0xE10, 0xA08, 0x1000, 0xC00);
        pkt_s4(&pkt, 0xC10, 0xC10, 0xE00, 0xE00);
        pkt_s4(&pkt, 0xE10, 0xC10, 0x1000, 0xE00);
        pkt_s4(&pkt, 0x10, 0xE10, 0x200, 0x1000);
        pkt_s4(&pkt, 0x210, 0xE10, 0x400, 0x1000);
        pkt_s4(&pkt, 0x410, 0xE10, 0x600, 0x1000);
        pkt_s4(&pkt, 0x610, 0xE10, 0x800, 0x1000);
        pkt_s4(&pkt, 0x810, 0xE10, 0xA00, 0x1000);
        pkt_s4(&pkt, 0xA08, 0xE10, 0xC00, 0x1000);
        pkt_s4(&pkt, 0xC10, 0xE10, 0xE00, 0x1000);
        pkt_s4(&pkt, 0xE10, 0xE10, 0x1000, 0x1000);
        pkt_mscal(&pkt, base);
        pkt_align0(&pkt);
        pkt_close(&pkt);
    }
    D_003F73F0++;
    do {
        Node *st = stack;
        Node *s = &st[--n];
        s32 x0 = s->x0[0], x1 = s->x1[0], y0 = s->y0[0], y1 = s->y1[0];
        s32 mask = s->mask;

        if (x0 < x1 || y0 < y1) {
            if (mask != ALL_IN) {
                b1 = (Box){ { EDGE0(x0), EDGE1(x1) }, { EDGE0(y0), EDGE1(y1) }, { D_006BC8F8[0] - 480.0f, D_006BC8F8[0] } };
                arg = b1;
                mask = FUN_001b84e8(&arg, mask);
                if (!mask) continue;
            }
            if (x1 - x0 > y1 - y0) {
                s32 m = (x1 + x0) >> 1;
                /* asm vazios: só ordem e registradores; não geram instrução */
                asm("" : "=r"(mask) : "0"(mask), "r"(m), "r"(x1), "r"(y1));
                stack[n++] = (Node){ mask, { x0 }, { y0 }, { m }, { y1 } };
                {
                    Node *t = &stack[n];
                    s32 m1 = m + 1;
                    asm("" : "=r"(mask) : "0"(mask), "r"(t));
                    asm("" : "=r"(mask) : "0"(mask), "r"(m1));
                    *t = (Node){ mask, { m1 }, { y0 }, { x1 }, { y1 } };
                    n++;
                }
            } else {
                s32 m = (y1 + y0) >> 1;
                stack[n++] = (Node){ mask, { x0 }, { y0 }, { x1 }, { m } };
                stack[n++] = (Node){ mask, { x0 }, { m+1 }, { x1 }, { y1 } };
            }
        } else if (D_00571A50[y0][x0]) {
            s32 i, k;
            if (mask != ALL_IN) {
                arg = (Box){ { EDGE0(x0), EDGE1(x1) }, { EDGE0(y0), EDGE1(y1) }, { D_00571A50[y0][x0]->z0, D_00571A50[y0][x0]->z1 } };
                if (!FUN_001b84e8(&arg, mask)) continue;
            }
            k = D_00571A50[y0][x0]->n;
            for (i = 0; i < k; i++) ;
            *(u64 *)pkt.c.p = (u64)(s32)(__SIZE_TYPE__)D_00571A50[y0][x0] << 32 | 0x3000003F;
            pkt_begin(&pkt);
            pkt_u32(&pkt, D_00571A50[y0][x0]->n | 0x4000000);
            total += D_00571A50[y0][x0]->fading;
            if (most < D_00571A50[y0][x0]->fading) {
                most = D_00571A50[y0][x0]->fading;
                full = D_00571A50[y0][x0];
            }
            pkt_u32(&pkt, vif_unpack(dbl, 0x7C));
            dbl ^= 0x200;
        }
    } while (n > 0);
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_u32(&pkt, 0x50000002);
    ((u64 *)pkt.c.p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)pkt.c.p)[1] = 0xE;
    pkt.gif = (u64 *)pkt.c.p;
    pkt.c.p += 16;
    AD(D_003F72A0, 0x4E);
    *pkt.gif |= (((u64 *)pkt.c.p - pkt.gif) - 2) >> 1;
    pkt_close(&pkt);
    pkt_finish(&pkt);
    if (!D_003FAAE0) {
        FUN_00177078(D_00561900, D_003CBC28, D_003CBC38);
        D_003FAAE0 = 1;
    }
    {
        u8 *old = D_003FAA68;
        D_003FAA68 = pkt.c.p;
        {
            s32 tex = FUN_00177090(D_00561900);
            dma_list_add(old, 0, tex, 0, 0);
        }
    }
    if (total >= 46 && !D_003F73DC) D_003F73DC = full;
    if (D_003F73DC && D_003F73DC->fading <= 0) D_003F73DC = 0;
    if (D_003F73DC && !D_003F7360) {
        s32 i, j;
        for (i = 0; i < D_003F73DC->n; i++) {
            if (D_003F73DC->q[i].v[1].w != 0) break;
        }
        if (i < D_003F73DC->n) {
            fade(&D_003F73DC->q[0].v[0].w, i);
            if (D_003F73DC->q[i].v[0].w < 0) {
                for (j = i; j < D_003F73DC->n - 1; j++) quad_pull(&D_003F73DC->q[j]);
                dec(&D_003F73DC->n);
                dec(&D_003F73DC->fading);
                D_003F73DC = 0;
            }
        }
    }
}
