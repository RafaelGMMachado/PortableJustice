/* FUN_001ba550: monta o pacote DMA/VIF de um objeto do cenario (matriz, luz, textura) e o entrega.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8535, 1");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct Tex { char p0[0x14]; s32 f14; } Tex;

typedef struct Obj {
    s32 addr;           /* 0x00 */
    s32 qwc;            /* 0x04 */
    char p8[0x18];
    s32 tex;            /* 0x20 */
    u32 flags : 17;     /* 0x24 */
    u32 hi : 15;
    s32 v28, v2C, v30;  /* 0x28 */
    union {
        s16 id;         /* 0x34 */
        u32 w;          /* bit 16/17: sinal; bit 18: eixo */
        struct { s16 id, c, s; } r;
    } u;
} Obj;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
} Pkt;

extern s8 D_003F845C;
extern s8 D_003F8535;
extern s32 D_003F736C;
extern s32 D_003FAA60;
extern u8 *D_003FAA68;
extern s8 D_006A6800[];
extern char *D_006B0440[];
extern V4 D_006BC870[];
extern V3 D_006BC800[];

extern s32 dma_list_add(u8 *, s32, Tex *, s32, s32);
extern s32 game_is_paused(void);
extern s32 light_packet_ambient(Pkt *, s32);
extern s32 light_packet_nearest(Pkt *, Obj *);
extern void FUN_001b34b0(Tex *, s32);
extern void water_draw_surface(void *, Obj *, s32);
extern void world_object_draw(void *, Obj *, s32);
extern void world_emitter_update(Obj *);
extern void world_light_update(Obj *);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
#define AD(v, r) pkt_ad(&pkt, v, r)

static inline void pkt_u32(Pkt *k, u32 x) { *(*(u32 **)&k->p)++ = x; }
static inline void pkt_f32(Pkt *k, f32 x) { *(*(f32 **)&k->p)++ = x; }
#define F(x) pkt_f32(&pkt, x)

static inline u32 vif_unpack(u32 addr, u32 num, u32 vn, u32 vl)
{
    return (((addr | num << 16) | vl << 24) | vn << 26) | 0x60000000;
}

static inline s32 bit(u32 f, u32 m)
{
    s32 r = 0;

    if (f & m)
        r = 1;
    return r;
}

static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->p;
    k->p += 8;
}
static inline void pkt_alignC(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0xC)
        *q++ = 0;
    k->p = q;
}
static inline void pkt_align0(Pkt *k)
{
    u8 *q = k->p;
    while (((q - (u8 *)0) & 0xF) != 0)
        *q++ = 0;
    k->p = q;
}
static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_ref(Pkt *k, u64 a, s32 n)
{
    { u64 v = a << 32; v |= 0x30000000; v |= n; ((u64 *)k->p)[0] = v; }
    ((u64 *)k->p)[1] = 0;
    k->tag = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_dma(Pkt *k, u64 c)
{
    k->tag = (u64 *)k->p;
    pkt_ad(k, 0x10000000, c);
}
static inline void pkt_ret(Pkt *k)
{
    if (((s64)*k->tag >> 28 & 7) == 1) {
        *k->tag = (*k->tag & (s64)(s32)0x8FFFFFFF) | 0x60000000;
    } else {
        ((u64 *)k->p)[0] = 0x60000000;
        ((u64 *)k->p)[1] = 0;
        k->tag = 0;
        k->p += 16;
    }
}

void FUN_001ba550(void *self, Obj *o, s32 itop)
{
    Pkt pkt;
    V3 a;
    V3 b;
    Tex *tex = 0;

    if (o->flags & 0x80) {
        water_draw_surface(self, o, itop);
        return;
    }
    if (o->flags & 0x800) {
        world_object_draw(self, o, itop);
        return;
    }
    if ((o->flags & 0x4000) && !game_is_paused()) {
        world_emitter_update(o);
        return;
    }
    if ((o->flags & 0x8000) && !game_is_paused()) {
        world_light_update(o);
        return;
    }
    if (D_003F845C)
        return;
    if (!o->u.id)
        return;
    if (D_006A6800[o->u.id] != -1) {
        tex = (Tex *)(D_006B0440[D_006A6800[o->u.id]] + o->tex);
        if (!tex->f14) {
            FUN_001b34b0(tex, o->u.id);
#ifdef __mips__
            tex = 0;  /* no console uma thread prepara a textura; no PC ela já fica pronta aqui, e a peça sai neste quadro */
#endif
            D_003F8535 = 0;
        }
    } else {
        D_003F8535 = 0;
    }
    if (!tex || !tex->f14)
        return;

    pkt.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_u32(&pkt, 0x50000000 | (5 + bit(o->flags, 0x10)));
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0, 6);
    if (o->flags & 0x10) {
        AD(0x2A, 0x43);
        AD(9, 0x42);
    } else if (o->flags & 0x10000) {
        AD(0x48, 0x42);
    } else if (o->flags & 0x600) {
        AD(1, 0x42);
    } else {
        AD(2, 0x42);
    }
    if (o->flags & 0x400)
        AD(0x582F5, 0x47);
    else
        AD(0x587F4, 0x47);
    pkt_gifend(&pkt);
    pkt_u32(&pkt, itop | 0x04000000);
    {
        u64 lit = o->flags & 0x10;

        pkt_u32(&pkt, vif_unpack(0xC000, (u32)(lit >> 3) + 4, 3, 0));
    }
    if (o->flags & 1) {
        u16 ax = ((o->u.w >> 18) & 1);
        s32 ay = ((o->u.w >> 18) & 1) ^ 1;

        if (o->u.w & 0x10000) {
            F(-D_006BC870[ax].x);
            F(-D_006BC870[ax].y);
            F(-D_006BC870[ax].z);
            F(-D_006BC870[ax].w);
        } else {
            F(D_006BC870[ax].x);
            F(D_006BC870[ax].y);
            F(D_006BC870[ax].z);
            F(D_006BC870[ax].w);
        }
        if (o->u.w & 0x20000) {
            F(-D_006BC870[ay].x);
            F(-D_006BC870[ay].y);
            F(-D_006BC870[ay].z);
            F(-D_006BC870[ay].w);
        } else {
            F(D_006BC870[ay].x);
            F(D_006BC870[ay].y);
            F(D_006BC870[ay].z);
            F(D_006BC870[ay].w);
        }
    } else {
        f32 c = (f32)o->u.r.c * 0.00003051851f;
        f32 s = (f32)o->u.r.s * 0.00003051851f;

        F(c * D_006BC870[0].x + s * D_006BC870[1].x);
        F(c * D_006BC870[0].y + s * D_006BC870[1].y);
        F(c * D_006BC870[0].z + s * D_006BC870[1].z);
        F(c * D_006BC870[0].w + s * D_006BC870[1].w);
        if (o->flags & 0x40) {
            F(s * D_006BC870[0].x - c * D_006BC870[1].x);
            F(s * D_006BC870[0].y - c * D_006BC870[1].y);
            F(s * D_006BC870[0].z - c * D_006BC870[1].z);
            F(s * D_006BC870[0].w - c * D_006BC870[1].w);
        } else {
            f32 n = -s;

            F(n * D_006BC870[0].x + c * D_006BC870[1].x);
            F(n * D_006BC870[0].y + c * D_006BC870[1].y);
            F(n * D_006BC870[0].z + c * D_006BC870[1].z);
            F(n * D_006BC870[0].w + c * D_006BC870[1].w);
        }
    }
    F(D_006BC870[2].x);
    F(D_006BC870[2].y);
    F(D_006BC870[2].z);
    F(D_006BC870[2].w);
    F(D_006BC870[3].x);
    F(D_006BC870[3].y);
    F(D_006BC870[3].z);
    F(D_006BC870[3].w);
    if (o->flags & 0x10) {
        if (o->flags & 1) {
            s32 ax = (u16)((o->u.w >> 18) & 1);
            s32 ay = ((o->u.w >> 18) & 1) ^ 1;

            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 0.0f;
            b.x = 0.0f;
            b.y = 0.0f;
            b.z = 0.0f;
            if (o->u.w & 0x10000) {
                a.x = -D_006BC800[ax].x;
                b.x = -D_006BC800[ax].y;
            } else {
                a.x = D_006BC800[ax].x;
                b.x = D_006BC800[ax].y;
            }
            if (o->u.w & 0x20000) {
                a.y = -D_006BC800[ay].x;
                b.y = -D_006BC800[ay].y;
            } else {
                a.y = D_006BC800[ay].x;
                b.y = D_006BC800[ay].y;
            }
            a.z = D_006BC800[2].x;
            b.z = D_006BC800[2].y;
            F(a.x * 6.0f);
            F(b.x * 6.0f);
            F(a.y * 6.0f);
            F(b.y * 6.0f);
            F(a.z * 6.0f);
            F(b.z * 6.0f);
        } else {
            F(D_006BC800[0].x * 6.0f);
            F(D_006BC800[0].y * 6.0f);
            F(D_006BC800[1].x * 6.0f);
            F(D_006BC800[1].y * 6.0f);
            F(D_006BC800[2].x * 6.0f);
            F(D_006BC800[2].y * 6.0f);
        }
        if (D_003FAA60 & 4) {
            F((f32)(D_003F736C & 0x3FF) * 0.25f + 192.0f);
            F(192.0f);
        } else {
            F(192.0f);
            F(192.0f);
        }
    }
    pkt_u32(&pkt, 0x14000016);
    if (o->flags & 0x100) {
        o->flags &= ~0x100u;
        light_packet_ambient(&pkt, -0xE6);
        pkt_u32(&pkt, 0x04000000);
    } else if (o->flags & 0x2000) {
        light_packet_ambient(&pkt, 0xE6);
        pkt_u32(&pkt, 0x04000000);
    } else if (o->flags & 0x200) {
        light_packet_ambient(&pkt, 0);
        pkt_u32(&pkt, 0x04000000);
    } else if (!light_packet_nearest(&pkt, o)) {
        pkt_u32(&pkt, 0x04000001);
    } else {
        pkt_u32(&pkt, 0x04000000);
    }
    pkt_u32(&pkt, 0x14000034);
    pkt_u32(&pkt, 0x30000000);
    pkt_u32(&pkt, o->v28);
    pkt_u32(&pkt, o->v2C);
    pkt_u32(&pkt, o->v30);
    pkt_u32(&pkt, 0);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    pkt_ref(&pkt, o->addr, o->qwc);
    if (D_003FAA60 & 1) {
        pkt_dma(&pkt, 0x1400003C);
        pkt_ref(&pkt, o->addr, o->qwc);
    }
    pkt_ret(&pkt);
    {
        u8 *start = D_003FAA68;

        D_003FAA68 = pkt.p;
        dma_list_add(start, (o->flags & 0x200) ? 4 : 0, tex, 0, 0);
    }
}
