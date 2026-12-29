/* Sprite texturizado girado e escalado em torno do centro: calcula os quatro cantos e monta o pacote
   DMA/VIF/GIF. Compilada com -O2 -G8, como a FUN_001b01c0 (linha no function_flags.tsv).
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    union { u8 *p; u32 *w; } c;  /* 0x0: cursor */
    u64 *tag;                    /* 0x4 */
    u64 *gif;                    /* 0x8 */
    u32 *direct;                 /* 0xC */
} Pkt;

typedef struct {
    s16 w;
    s16 h;
} Img;

typedef struct V2 { f32 x, y; } __attribute__((aligned(16))) V2;

extern u8 *D_003FAA68;

extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern f32 lib_cosf(f32);
extern f32 lib_sinf(f32);
extern s32 dma_list_add(u8 *, s32, Img *, s32, s32);

static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}
static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->c.p)[0] = v;
    ((u64 *)k->c.p)[1] = r;
    k->c.p += 16;
}
static inline void pkt_u32(Pkt *k, u32 x)
{
    *k->c.w++ = x;
}
static inline void pkt_begin(Pkt *k)
{
    k->tag = (u64 *)k->c.p;
    k->c.p += 8;
}
static inline void pkt_direct(Pkt *k)
{
    k->direct = k->c.w;
    *k->c.w++ = 0x50000000;
}
static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->c.p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->c.p)[1] = 0xE;
    k->gif = (u64 *)k->c.p;
    k->c.p += 16;
}
static inline void pkt_rgbaq(Pkt *k, u32 c, f32 q)
{
    *(u32 *)k->c.p = c;
    ((f32 *)k->c.p)[1] = q;
    ((u64 *)k->c.p)[1] = 1;
    k->c.p += 16;
}
static inline void pkt_xyz(Pkt *k, f32 x, f32 y)
{
    pkt_ad(k, (s32)x | (s64)(s32)y << 16 | (u64)0xA000 << 20, 5);
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->c.p - k->gif) - 2) >> 1;
}
static inline void pkt_directend(Pkt *k)
{
    u8 *end = k->c.p - 4;

    *k->direct |= (end - (u8 *)k->direct) >> 4;
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->c.p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_align(Pkt *k)
{
    u8 *p = k->c.p;

    while (((__SIZE_TYPE__)p & 0xF) != 0xC) {
        *p++ = 0;
    }
    k->c.p = p;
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
static inline void pkt_send(Pkt *k, s32 a, Img *b)
{
    u8 *old = D_003FAA68;

    D_003FAA68 = k->c.p;
    dma_list_add(old, a, b, 0, 0);
}

void FUN_001afa90(Img *img, f32 x, f32 y, f32 angle, f32 scale, f32 z, s32 ctx, u32 color)
{
    V2 p0, p1, p2, p3, ax, ay;
    Pkt k;
    f32 hw;
    f32 hh;
    f32 a;
    f32 sx;
    f32 sy;
    f32 isx;
    f32 isy;

    hw = img->w >> 1;
    hh = img->h >> 1;
    angle /= 180.0f;
    a = angle * 3.1415927f;
    a = -a;
    sx = (f32)FUN_0019c300(0x3E8) * 0.001f;
    sy = (f32)FUN_0019c328(0x3E8) * 0.001f;
    v2_set(&p0, 0.0f, 0.0f);
    v2_set(&p1, 0.0f, 0.0f);
    v2_set(&p2, 0.0f, 0.0f);
    v2_set(&p3, 0.0f, 0.0f);
    v2_set(&ax, 0.0f, 0.0f);
    v2_set(&ay, 0.0f, 0.0f);
    isx = 1.0f / sx;
    isy = 1.0f / sy;
    ax.x = lib_cosf(a);
    ax.y = lib_sinf(a);
    a += 1.5707964f;
    ay.x = lib_cosf(a);
    ay.y = lib_sinf(a);
    v2_set(&p0, scale * (ax.x * -hw + ax.y * -hh * sx * isy), scale * (ay.x * -hw * isx * sy + ay.y * -hh));
    v2_set(&p1, scale * (ax.x * hw + ax.y * -hh * sx * isy), scale * (ay.x * hw * isx * sy + ay.y * -hh));
    v2_set(&p3, scale * (ax.x * hw + ax.y * hh * sx * isy), scale * (ay.x * hw * isx * sy + ay.y * hh));
    v2_set(&p2, scale * (ax.x * -hw + ax.y * hh * sx * isy), scale * (ay.x * -hw * isx * sy + ay.y * hh));
    x -= (f32)(screen_width() >> 1);
    y -= (f32)(FUN_0031c488() >> 1);
    k.c.p = D_003FAA68;
    pkt_begin(&k);
    pkt_u32(&k, 0x11000000);
    pkt_align(&k);
    pkt_direct(&k);
    pkt_gif(&k);
    x *= 32.0f;
    y *= 16.0f;
    x += 32768.0f;
    y += 32768.0f;
    pkt_ad(&k, 0, 0x3F);
    pkt_ad(&k, 0, 6);
    pkt_ad(&k, 0x61, 0x14);
    pkt_ad(&k, 0x44, 0x42);
    pkt_ad(&k, 0x3001D, 0x47);
    pkt_ad(&k, (img->w << 14) | 5 | (u64)img->h << 34, 8);
    pkt_ad(&k, 0x15C, 0);
    pkt_rgbaq(&k, color, 0.0f);
    pkt_ad(&k, 0, 3);
    pkt_xyz(&k, x + p0.x * 32.0f, y + p0.y * 16.0f);
    pkt_ad(&k, (img->h >> 1) << 20, 3);
    pkt_xyz(&k, x + p2.x * 32.0f, y + p2.y * 16.0f);
    pkt_ad(&k, (s64)img->w << 4, 3);
    pkt_xyz(&k, x + p1.x * 32.0f, y + p1.y * 16.0f);
    pkt_ad(&k, img->w << 4 | (img->h >> 1) << 20, 3);
    pkt_xyz(&k, x + p3.x * 32.0f, y + p3.y * 16.0f);
    pkt_gifend(&k);
    pkt_directend(&k);
    pkt_close(&k);
    pkt_finish(&k);
    pkt_send(&k, ctx, img);
}
