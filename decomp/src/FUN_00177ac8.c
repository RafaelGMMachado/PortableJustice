/* FUN_00177ac8: desenha o minimapa. Primeiro os marcadores (um triângulo com sombra por item que `next`
 * devolve), depois o mapa em faixas de 30 colunas enviadas ao VU1; envia com FUN_0011a3e0.
 * Métodos inline = classe de pacote do g++ (os mesmos de FUN_00180560). */
#include "../include/function_names.h"
asm(".extern D_003F7C40, 4");
asm(".extern D_003F7C44, 4");
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Ang { u16 a, pad; } Ang;

typedef struct Pkt {
    union { u8 *p; u32 *w; f32 *f; } c; /* 0x0: cursor */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

struct O { char pad[0x6C]; s32 f6c; };
typedef struct Ent { char *name; s32 addr; s32 size; } Ent;

/* Devolve o item `i` (posição, ângulo, cor e escala): 0 = vazio, -1 = fim. */
typedef s32 (*Next)(s32 i, V3 *pos, Ang *ang, s32 *r, s32 *g, s32 *b, f32 *scale);

extern u8 *D_003FAA68;
extern s64 D_003F72A8;
extern s32 D_003F72BC;
extern s32 D_003F72C0;
extern s32 D_003F7C40;
extern s32 D_003F7C44;
extern char D_003F7C48[];
extern f32 D_003FAE08;
extern f32 D_003FAE0C;
extern s32 D_003FAE10;
extern s32 D_003FAE14;
extern V2 D_003A5750[];
extern char D_003D0800[];
extern u8 D_005B6BD0[];

extern s32 screen_scale_x(f32);
extern s32 FUN_0019c088(f32);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern s32 FUN_00179858(struct O *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 lib_floorf(f32);
extern f32 lib_ceilf(f32);
extern void FUN_00179800(V2 *, f32 *, f32 *);
extern void FUN_00179158(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, V2 *);
extern s32 *lump_get(char *);
extern Ent *lump_find_entry(s32 *, char *, s32);
extern void *lib_memcpy(void *, void *, s32);
extern s32 dma_list_add(u8 *, s32, s32, s32, s32);

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->c.p)[0] = v;
    ((u64 *)k->c.p)[1] = r;
    k->c.p += 16;
}
#define AD(v, r) pkt_ad(&u.pkt, v, r)

static inline void pkt_u32(Pkt *k, u32 x)
{
    *k->c.w++ = x;
}
static inline void pkt_mscal(Pkt *k, s32 a) { pkt_u32(k, a | 0x14000000); }
static inline void pkt_f32(Pkt *k, f32 x)
{
    *k->c.f++ = x;
}
static inline void pkt_v4(Pkt *k, f32 x, f32 y, f32 z, f32 w)
{
    pkt_f32(k, x);
    pkt_f32(k, y);
    pkt_f32(k, z);
    pkt_f32(k, w);
}
static inline void pkt_i4(Pkt *k, u32 x, u32 y, u32 z, u32 w)
{
    pkt_u32(k, x);
    pkt_u32(k, y);
    pkt_u32(k, z);
    pkt_u32(k, w);
}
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
static inline void pkt_start(Pkt *k)
{
    k->c.p = D_003FAA68;
    pkt_begin(k);
    pkt_u32(k, 0x11000000);
    pkt_alignC(k);
    pkt_gif(k);
}
static inline void pkt_send(Pkt *k, s32 a, s32 b)
{
    u8 *old = D_003FAA68;
    D_003FAA68 = k->c.p;
    dma_list_add(old, a, b, 0, 0);
}

static inline u64 gs_scissor(s32 x0, s32 x1, s32 y0, s32 y1)
{
    return (u64)x0 | (u64)x1 << 16 | (u64)y0 << 32 | (u64)y1 << 48;
}
static inline u64 gs_xyz(s32 x, s32 y, s32 z)
{
    return (u64)x | (u64)y << 16 | (u64)z << 32;
}
/* Célula (x, y) do mapa: 2 bytes cada, 0xD8 por linha. */
static inline u8 *cell(u8 *map, s32 x, s32 y) { return &map[y * 0x1B0 + x * 2]; }
static inline u32 vif_unpack(s32 addr, s32 num, u32 fmt)
{
    u32 v = addr | num << 16;
    v |= 0x2004000;
    v |= 0x4000000;
    v |= 0x60000000;
    return v;
}
static inline u32 rgba(u32 r, u32 g, u32 b, u32 a)
{
    return r | g << 8 | b << 16 | a << 24;
}

static inline const s32 *imax(const s32 *a, const s32 *b) { return *a < *b ? b : a; }
static inline const s32 *imin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline f32 fmax2(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline f32 fmin2(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
static inline void v2_set(V2 *o, f32 x, f32 y) { o->x = x; o->y = y; }
static inline void v3_set(V3 *o, f32 x, f32 y, f32 z) { o->x = x; o->y = y; o->z = z; }

#define SWAP(a, b) { s32 t_ = a; a = b; b = t_; }

/* Contador do timer 0 do EE (só mede o tempo gasto aqui). */
#ifdef __mips__
#define TIMER0 (*(volatile s32 *)0x10000000)
#else
#define TIMER0 0
#endif

/* Pixels do GS por ponto da tela, e um lado do recorte; o port troca numa imagem mais larga que 4:3 (port/app/minimap.c). */
#ifndef MAP_ACROSS
#define MAP_ACROSS 2.0f
#define MAP_SIDE(x) (x)
#endif

/* Um vértice do triângulo do marcador, girado em torno de (X, Y). */
#define VERTEX(X, Y) { \
    f32 x; \
    x = D_003A5750[i].x * size * mscale; \
    if (scale == 0.0f) \
        x *= 0.0f; \
    t = D_003A5750[i].y * size * mscale; \
    if (scale == 0.0f) \
        t *= 0.0f; \
    y = t; \
    AD(gs_xyz((s32)((X + (x * dx.x + y * dx.y)) * 32.0f + 32768.0f), \
              (s32)((Y + (x * dy.x + y * dy.y)) * 16.0f + 32768.0f), 10), 5); }

void automap_draw(struct O *obj, V2 *at, Next next, s16 yaw, f32 cx, f32 cy, f32 scale, f32 w, f32 h, f32 size)
{
    V2 ax;
    V2 ay;
    V3 pos;
    Ang ang;
    union { Pkt pkt; V2 at; } u;
    V2 mp;
    V2 dx;
    V2 dy;
    s32 x0, y0, x1, y1;
    s32 r, g, b;
    f32 mscale;
    f32 tx, ty;
    f32 line;
    s32 time;
    f32 py;

    cx = screen_scale_x(cx);
    cy = FUN_0019c088(cy);
    w = screen_scale_x(w);
    h = FUN_0019c088(h);
    line = fmax2(0.5f, scale * 0.75f);
    if (screen_width() > 0x280)
        scale *= 1.25f;
    cx -= screen_width() >> 1;
    cy -= FUN_0031c488() >> 1;
    py = 0.0f;
    tx = 0.0f;
    ty = 0.0f;
    v2_set(&ax, 0.0f, 0.0f);
    v2_set(&ay, 0.0f, 0.0f);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    r = 0;
    g = 0;
    b = 0;
    ang.a = 0;
    mscale = 0.0f;
    if (FUN_00179858(obj, w)) {
        s32 ih, icy;
        f32 hw;
        f32 uu, vv;
        f32 axx, axy, ayx, ayy;
        f32 ox, oy;
        f32 rad;
        s32 tx0, ty0, tx1, ty1;
        s32 x;
        s32 up, dn;

        time = TIMER0;
        hw = (s32)w;
        ih = (s32)h;
        icy = (s32)cy;
        up = ih - 0xDC;
        dn = ih + 0xDC;
        x0 = (s32)(cx - hw) + 0x140;
        y0 = icy - up;
        x1 = (s32)(cx + hw) + 0x140;
        y1 = icy + dn;
        { s32 z = 0; x0 = *imax(&x0, &z); }
        { s32 z = 0; y0 = *imax(&y0, &z); }
        { s32 z = 0x27F; x1 = *imin(&x1, &z); }
        { s32 z = 0x1BF; y1 = *imin(&y1, &z); }
        ax.x = FUN_00142c98(-yaw);
        ax.y = FUN_00142d50(-yaw);
        ay.x = -FUN_00142d50(-yaw);
        ay.y = FUN_00142c98(-yaw);
        axx = ax.x * 7.5f * scale;
        axy = ax.y * 7.5f * scale;
        ayx = -ay.x * 7.5f * scale;
        ayy = -ay.y * 7.5f * scale;
        uu = D_003FAE08 + at->x * 0.0083f;
        vv = D_003FAE0C + at->y * 0.0083f;
        rad = hw * 1.333f / scale / 7.5f;
        ox = cx - (uu * axx + vv * ayx);
        oy = cy - (uu * axy + vv * ayy);
        tx0 = lib_floorf(fmax2(uu - rad - 1.0f, 0.0f));
        ty0 = lib_floorf(fmax2(vv - rad - 1.0f, 0.0f));
        tx1 = lib_ceilf(fmin2(uu + rad, D_003FAE10));
        ty1 = lib_ceilf(fmin2(vv + rad, D_003FAE14));
        if (tx0 < tx1 && ty0 < ty1) {
            if (scale > 0.125f) {
                s32 n = 0;
                s32 id = next(n++, &pos, &ang, &r, &g, &b, &mscale);

                pkt_start(&u.pkt);
                AD(0, 0x3F);
                AD(0, 6);
                AD(0x61, 0x14);
                AD(0x44, 0x42);
                AD(0x3001D, 0x47);
                AD(gs_scissor(MAP_SIDE(x0 * 2), MAP_SIDE(x1 * 2), y0, y1), 0x40);
                while (id != -1) {
                    if (id) {
                        f32 px;
                        s32 a;
                        f32 t, y;
                        s32 i;

                        v2_set(&mp, pos.x, pos.y);
                        FUN_00179800(&mp, &tx, &ty);
                        px = ox + tx * axx + ty * ayx;
                        py = oy + tx * axy + ty * ayy;
                        a = (yaw + ang.a - 0x3FFF) & 0xFFFF;
                        v2_set(&dx, 0.0f, 0.0f);
                        v2_set(&dy, 0.0f, 0.0f);
                        dx.x = FUN_00142c98(a);
                        dx.y = FUN_00142d50(a);
                        dy.x = -dx.y;
                        dy.y = dx.x;
                        AD(0x43, 0);
                        pkt_rgbaq(&u.pkt, 0x60000000, 0.0f);
                        for (i = 0; i < 3; i++)
                            VERTEX(px + 2.0f, py + 2.0f)
                        AD(3, 0);
                        pkt_rgbaq(&u.pkt, rgba(r, g, b, 0x80), 0.0f);
                        for (i = 0; i < 3; i++)
                            VERTEX(px, py)
                    }
                    id = next(n++, &pos, &ang, &r, &g, &b, &mscale);
                }
                AD(gs_scissor(0, 0x4FF, D_003F72BC, D_003F72C0), 0x40);
                pkt_gifend(&u.pkt);
                pkt_close(&u.pkt);
                pkt_finish(&u.pkt);
                pkt_send(&u.pkt, 5, 0);
            }
            u.at = *at;
            FUN_00179158(ox, oy, axx, axy, ayx, ayy, line, cx, cy, scale, yaw, &u.at);
            for (x = tx0; x < tx1; x += 0x1D) {
                s32 end = x + 0x1E;
                s32 n = *imin(&end, &tx1) - x;
                s32 qwc, base, buf, i, y;
                Ent *e;

                pkt_start(&u.pkt);
                AD(0, 0x3F);
                AD(0, 6);
                AD(1, 0x14);
                AD(D_003F72A8, 0x4E);
                AD(0x3001C, 0x47);
                AD(0x44, 0x42);
                pkt_rgbaq(&u.pkt, 0x80808080, 0.0f);
                AD((u64)0x12123030 << 32 | 0x12123030, 0x44);
                AD(gs_scissor(MAP_SIDE(x0 * 2), MAP_SIDE(x1 * 2), y0, y1), 0x40);
                pkt_gifend(&u.pkt);
                pkt_align0(&u.pkt);
                pkt_close(&u.pkt);

                e = lump_find_entry(lump_get(D_003F7C48), D_003D0800, 1);
                qwc = (e->size + 15) >> 4;
                *(u64 *)u.pkt.c.p = (u64)e->addr << 32 | (qwc | 0x30000000);
                qwc *= 16;
                base = (0x4000 - qwc) >> 3;
                pkt_begin(&u.pkt);
                pkt_u32(&u.pkt, 0);
                pkt_u32(&u.pkt, base | qwc << 13 | 0x4A000000);
                pkt_begin(&u.pkt);
                pkt_u32(&u.pkt, 0x6C0F0000);
                pkt_v4(&u.pkt, MAP_ACROSS * (ox + x * axx + ty0 * ayx) + 2048.0f, oy + x * axy + ty0 * ayy + 2048.0f, 0.0f, 0.0f);
                pkt_v4(&u.pkt, MAP_ACROSS * axx, axy, 0.0f, 0.0f);
                pkt_v4(&u.pkt, MAP_ACROSS * ayx, ayy, 0.0f, 0.0f);
                pkt_v4(&u.pkt, 9.9f, 0.0f, 0.0f, 0.0f);
                pkt_v4(&u.pkt, 0.0f, 9.9f, 0.0f, 0.0f);
                pkt_u32(&u.pkt, (n - 1) | 0x8000);
                pkt_u32(&u.pkt, 0xC0AE4000);
                pkt_u32(&u.pkt, 0x31531531);
                pkt_u32(&u.pkt, 0x5315);
                pkt_i4(&u.pkt, n, 0, 0, 0);
                for (i = 0; i < 8; i++) {
                    s32 b0 = i & 1, b1 = i & 2, b2 = i & 4;
                    s32 a = 0, b = 3, c = 6, d = 9;

                    if (b0) {
                        SWAP(a, c)
                        SWAP(b, d)
                    }
                    if (b1) {
                        SWAP(a, b)
                        SWAP(c, d)
                    }
                    if (b2)
                        SWAP(b, c)
                    pkt_i4(&u.pkt, a, b, c, d);
                }
                pkt_mscal(&u.pkt, base);
                buf = 0x200;
                for (y = ty0; y < ty1; y++) {
                    pkt_u32(&u.pkt, vif_unpack(buf, n, 0x2004000));
                    lib_memcpy(u.pkt.c.p, cell(D_005B6BD0, x, y), n * 2);
                    u.pkt.c.p += n * 2;
                    pkt_align0(&u.pkt);
                    pkt_mscal(&u.pkt, base + 2);
                    buf ^= 0x200;
                }
                pkt_align0(&u.pkt);
                pkt_u32(&u.pkt, 0x11000000);
                pkt_alignC(&u.pkt);
                pkt_gif(&u.pkt);
                AD((u64)0x31317575 << 32 | 0x31317575, 0x44);
                AD(gs_scissor(0, 0x4FF, D_003F72BC, D_003F72C0), 0x40);
                pkt_gifend(&u.pkt);
                pkt_close(&u.pkt);
                pkt_finish(&u.pkt);
                {
                    u8 *old = D_003FAA68;
                    D_003FAA68 = u.pkt.c.p;
                    dma_list_add(old, 5, *(s32 *)((char *)obj + 0x6C), 0, 0);
                }
            }
            D_003F7C40 += TIMER0 - time;
            D_003F7C44++;
        }
    }
}
