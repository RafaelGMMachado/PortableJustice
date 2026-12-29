/* FUN_00180560: monta o pacote DMA/VIF/GIF de registradores do GS (pkt na pilha = cursor do pacote,
 * copiado de D_003FAA68 e devolvido no fim) e envia com FUN_0011a3e0. Métodos inline = classe do g++. */
#include "../include/function_names.h"
asm(".extern D_003F7D20, 4");
asm(".extern D_003F7D28, 1");
asm(".extern D_003F7D2C, 4");
asm(".extern D_003F7D30, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

struct Obj { char p0[0x48]; u16 f48; };

extern u8 *D_003FAA68;
extern s32 D_003F7D20;
extern s8 D_003F7D28;
extern s32 D_003F7D2C;
extern s32 D_003F7D30;
extern s64 D_003F72A0;
extern s64 D_003F72A8;
extern s32 D_003F72BC;
extern s32 D_003F72C0;
extern s32 D_003FAF1C;
extern s32 D_003FAF20;
extern s32 D_003FAF24;
extern s32 D_003FAF28;
extern char D_006BC8B0[];

extern void lib_memset(void *, s32, s32);
extern void FUN_00141430(void *, s32, void *);
#ifdef __mips__
extern void FUN_0017e3e8(Pkt *, void *, V3, struct Obj *, s32);
#else
extern void FUN_0017e3e8(Pkt *, void *, BYREF(V3), struct Obj *, s32);
#endif
extern void FUN_00107fc8(Pkt *, s32);
extern void FUN_0017da88(Pkt *, struct Obj *, s32, s32, s32);
extern void FUN_0017e7f8(struct Obj *, s32, s32);
#ifdef __mips__
extern void FUN_0017d720(Pkt *, struct Obj *, s32, s32);
#else
extern void FUN_0017d720(Pkt *, struct Obj *, long long, s32);
#endif
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
static inline void pkt_dma(Pkt *k, u64 c)
{
    k->tag = (u64 *)k->p;
    pkt_ad(k, 0x10000000, c);
}

static inline u64 gs_scissor(s32 x0, s32 x1, s32 y0, s32 y1)
{
    return (u64)x0 | (u64)x1 << 16 | (u64)y0 << 32 | (u64)y1 << 48;
}

static inline u64 gs_test(s32 ate, s32 atst, s32 aref, s32 afail, s32 date, s32 datm, s32 zte, s32 ztst)
{
    return ate | atst << 1 | aref << 4 | afail << 12 | date << 14 | datm << 15 | zte << 16 | ztst << 17;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

static inline void mzero(void *m) { lib_memset(m, 0, 0x40); }
static inline void pkt_align(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0xC)
        *q++ = 0;
    k->p = q;
}

static inline void pkt_u32(Pkt *k, u32 x)
{
    u32 *q = (u32 *)k->p;
    *q = x;
    k->p = (u8 *)(q + 1);
}

static inline void pkt_gif(Pkt *k)
{
    k->vif = (u32 *)k->p;
    pkt_u32(k, 0x50000000);
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

static inline void pkt_close(Pkt *k)
{
    *k->gif |= (s64)(((u64 *)k->p - k->gif) - 2) >> 1;
    { u8 *e = k->p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}

#ifdef __mips__
s32 gs_send_registers(struct Obj *obj, s32 a1, s32 a2, V3 v, s32 t0, s32 t1, s32 t2, s32 t3, s32 st)
#else
s32 gs_send_registers(struct Obj *obj, s32 a1, s32 a2, BYREF_PARAM(V3, v), s32 t0, s32 t1, s32 t2, s32 t3, s32 st)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, v)
#endif
    V3 gap; /* slot de temporário do g++ (sp+0x10), nunca usado; acerta o frame */
    char buf[0x40];
    Pkt pkt;
    u8 *old;

    mzero(buf);
    pkt.p = D_003FAA68;
    FUN_00141430(buf, t0, D_006BC8B0);
#ifdef __mips__
    FUN_0017e3e8(&pkt, buf, v, obj, D_003F7D28);
#else
    FUN_0017e3e8(&pkt, buf, BYREF_ARG(v), obj, D_003F7D28);
#endif
    if (D_003F7D20) {
        pkt.tag = (u64 *)pkt.p;
        pkt.p += 8;
        pkt_align(&pkt);
        pkt_gif(&pkt);
        if (D_003F7D20 & 1) {
            AD(D_003F72A8, 0x4E);
            AD(D_003F72A8, 0x4F);
        }
        if (D_003F7D20 & 0x28) {
            s32 a = 1, b = 0;
            if (D_003F7D20 & 8) {
                a = 0;
                b = 2;
            }
            AD(gs_test(1, a, 1, b, 0, 0, 1, (D_003F7D20 & 0x20) ? 1 : 2), 0x47);
            AD(gs_test(1, a, 1, b, 0, 0, 1, (D_003F7D20 & 0x20) ? 1 : 2), 0x48);
        }
        if (D_003F7D20 & 2)
            AD((u64)0x12123030 << 32 | 0x12123030, 0x44);
        if (D_003F7D20 & 4) {
            AD(gs_scissor(D_003FAF1C, D_003FAF24, D_003FAF20, D_003FAF28), 0x40);
            AD(gs_scissor(D_003FAF1C, D_003FAF24, D_003FAF20, D_003FAF28), 0x41);
        }
        if (D_003F7D20 & 0x10) {
            AD(0, 0x1A);
            AD(0x80, 0x1B);
        }
        pkt_close(&pkt);
    }
    if (!t1) {
        pkt_dma(&pkt, 0x1400001E);
    } else {
        if (!t3)
            FUN_00107fc8(&pkt, t1);
        pkt_dma(&pkt, 0x1400000C);
    }
    if ((obj->f48 & 0x20) && D_003F7D30 > 0)
        FUN_0017da88(&pkt, obj, 1, D_003F7D2C, D_003F7D30);
    if (obj->f48 & 0x40)
        FUN_0017e7f8(obj, t1, t0);
    FUN_0017d720(&pkt, obj, t2, st);
    if (D_003F7D20) {
        pkt.tag = (u64 *)pkt.p;
        pkt.p += 8;
        pkt_u32(&pkt, 0x11000000);
        pkt_align(&pkt);
        pkt_gif(&pkt);
        if (D_003F7D20 & 1) {
            AD(D_003F72A0, 0x4E);
            AD(D_003F72A0, 0x4F);
        }
        if (D_003F7D20 & 0x28)
            AD(0x50013, 0x48);
        if (D_003F7D20 & 2)
            AD((u64)0x31317575 << 32 | 0x31317575, 0x44);
        if (D_003F7D20 & 4) {
            AD(gs_scissor(0, 0x4FF, D_003F72BC, D_003F72C0), 0x40);
            AD(gs_scissor(0, 0x4FF, D_003F72BC, D_003F72C0), 0x41);
        }
        if (D_003F7D20 & 0x10)
            AD(1, 0x1A);
        pkt_close(&pkt);
    }
    {
        s64 t = *pkt.tag;
        if (((t >> 28) & 7) == 1) {
            *pkt.tag = (t & ~0x70000000) | 0x60000000;
        } else {
            AD(0x60000000, 0);
            pkt.tag = 0;
        }
    }
    /* O sw de D_003FAA68 tem de sair depois do "move t0,zero" (o reorg leva o sw ao delay slot do jal).
     * Os 4 asm vazios (sem código) copiam p para p: cada um é 1 ciclo a mais no sched1 entre a carga de
     * pkt.p e o sw, e o move t0 passa à frente. Com 1-3 a ordem não muda (o asm também ocupa slot). */
    old = D_003FAA68;
    {
        u8 *p = pkt.p;
        asm("" : "=r"(p) : "0"(p));
        asm("" : "=r"(p) : "0"(p));
        asm("" : "=r"(p) : "0"(p));
        asm("" : "=r"(p) : "0"(p));
        D_003FAA68 = p;
    }
    return dma_list_add(old, a2, a1, t3, 0);
}
