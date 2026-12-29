#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

typedef struct Obj { char p0[0x50]; u64 alpha; } Obj;

extern u8 *D_003FAA68;
extern s8 D_003F7D24;

extern void lib_memset(void *, s32, s32);
extern s32 FUN_00141430(void *, s32, s32);
#ifdef __mips__
extern void FUN_0017d720(Pkt *, Obj *, s32, s32);
#else
extern void FUN_0017d720(Pkt *, Obj *, long long, s32);
#endif
extern void dma_list_add(u8 *, s32, s32, s32, s32);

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

static inline void mzero(void *m) { lib_memset(m, 0, 0x40); }

static inline void pkt_u32(Pkt *k, u32 x)
{
    u32 *q = (u32 *)k->p;
    *q++ = x;
    k->p = (u8 *)q;
}

static inline void pkt_f32(Pkt *k, f32 x)
{
    f32 *q = (f32 *)k->p;
    *q = x;
    k->p = (u8 *)(q + 1);
}

static inline void pkt_s16(Pkt *k, s32 x)
{
    s16 *q = (s16 *)k->p;
    *q = x;
    k->p = (u8 *)(q + 1);
}

static inline void pkt_gif(Pkt *k, u32 cmd)
{
    pkt_u32(k, cmd);
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

#ifdef __mips__
void FUN_00115e18(Obj *obj, s32 a1, s32 a2, V3 v, s32 t0, s32 t1)
#else
void FUN_00115e18(Obj *obj, s32 a1, s32 a2, BYREF_PARAM(V3, v), s32 t0, s32 t1)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, v)
#endif
    f32 buf[16];
    Pkt pkt;
    u8 *old;
    f32 *cor;
    s16 *uv;
    Pkt *k;

    mzero(buf);
    k = &pkt;
    pkt.p = D_003FAA68;
    FUN_00141430(buf, t0, t1);
    k->tag = (u64 *)k->p;
    k->p += 8;
    pkt_u32(k, 0x11000000);
    {
        u8 *q = k->p;
        while (((q - (u8 *)0) & 0xF) != 0xC)
            *q++ = 0;
        k->p = q;
    }
    pkt_gif(k, 0x50000005);
    pkt_ad(k, 0, 0x3F);
    pkt_ad(k, 0, 6);
    pkt_ad(k, obj->alpha, 0x42);
    pkt_ad(k, 0x507F5, 0x47);
    *k->gif |= (s64)(((u64 *)k->p - k->gif) - 2) >> 1;
    pkt_u32(k, 0x6C04C000);
    pkt_f32(k, buf[0]);
    pkt_f32(k, buf[1]);
    pkt_f32(k, buf[2]);
    pkt_f32(k, buf[3]);
    pkt_f32(k, buf[4]);
    pkt_f32(k, buf[5]);
    pkt_f32(k, buf[6]);
    pkt_f32(k, buf[7]);
    pkt_f32(k, buf[8]);
    pkt_f32(k, buf[9]);
    pkt_f32(k, buf[10]);
    pkt_f32(k, buf[11]);
    pkt_f32(k, buf[12]);
    pkt_f32(k, buf[13]);
    pkt_f32(k, buf[14]);
    pkt_f32(k, buf[15]);
    pkt_u32(k, D_003F7D24 | 0x04000000);
    pkt_u32(k, 0x14000002);
    pkt_u32(k, 0x6C03C000);
    cor = (f32 *)k->p;
    k->p += 0x30;
    pkt_u32(k, 0x14000010);
    pkt_u32(k, 0x6D058000);
    uv = (s16 *)k->p;
    k->p += 0x20;
    pkt_s16(k, 0x18);
    pkt_s16(k, 0x18);
    pkt_s16(k, 0x18);
    pkt_s16(k, 0);
    pkt_u32(k, 0x14000024);
    {
        s32 i;

        for (i = 0; i < 4; i++) {
            uv[i * 4 + 2] = 0x20;
            uv[i * 4 + 1] = 0x20;
            uv[i * 4 + 0] = 0x20;
            uv[i * 4 + 3] = 0;
            cor[i + 8] = 0.5f;
            cor[i + 4] = 0.5f;
            cor[i + 0] = 0.5f;
        }
    }
    {
        u8 *q = k->p;
        while ((q - (u8 *)0) & 0xF)
            *q++ = 0;
        k->p = q;
    }
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
    pkt_dma(k, 0x1400001E);
    FUN_0017d720(k, obj, -1, 0);
    {
        s64 t = *k->tag;
        if (((t >> 28) & 7) == 1) {
            *k->tag = (t & ~0x70000000) | 0x60000000;
        } else {
            pkt_ad(k, 0x60000000, 0);
            k->tag = 0;
        }
    }
    old = D_003FAA68;
    D_003FAA68 = k->p;
    dma_list_add(old, a2, a1, 0, 0);
}
