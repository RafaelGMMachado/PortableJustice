/* FUN_001b9260: desenha uma superficie de agua do cenario: pega (ou renova) a grade de alturas dela, monta o pacote
 * de registradores do GS e a matriz, chama a lista da grade e, de vez em quando, solta um respingo.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8558, 4");
asm(".extern D_003F8560, 4");
asm(".extern D_003F8564, 4");
asm(".extern D_003F8598, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct M34 { V3 r[3]; V3 t; } M34;

typedef struct Water {
    u8 pad0[0x40];
    u8 list[0x1250];        /* 0x0040 */
    s32 id;                 /* 0x1290 */
    s32 time;               /* 0x1294 */
    struct Water *next;     /* 0x1298 */
    struct Water *prev;     /* 0x129C */
} Water;

typedef struct Desc {
    s16 west, east, north, south;
    Water *w;               /* 0x08 */
} Desc;

typedef struct Obj {
    Desc *desc;         /* 0x00 */
    s32 qwc;            /* 0x04 */
    V3 lo;              /* 0x08 */
    V3 hi;              /* 0x14 */
    s32 tex;            /* 0x20 */
    u32 flags;          /* 0x24 */
    s32 v28, v2C, v30;  /* 0x28 */
} Obj;

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

extern struct { Water *w; } D_003FB16C;
extern Water *D_003FB170;
extern struct { s32 t; } D_003F736C;
extern struct { u32 seed; } D_003F7278;
extern u8 *D_003FAA68;
extern s32 D_003FAA60;
extern s32 D_003F8558, D_003F855C;
extern f32 D_003F8560, D_003F8564;
extern void *D_003F8598;
extern s32 D_003FB154, D_003FB158;
extern f32 D_006BC8B0[];
extern char D_006BF108[], D_006BF0B0[];

extern s32 dma_list_add(u8 *, s32, void *, s32, s32);
extern void FUN_00141430(f32 *, M34 *, f32 *);
extern s32 game_is_paused(void);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 world_ground_height(void *, V3 *, f32);
extern Water *FUN_001b8e80(void *, Obj *);
extern void FUN_001b8ef0(void *, Desc *);
extern void FUN_001bb550(void *, V3 *, f32, f32);
extern f32 lib_floorf(f32);
extern void *lib_memset(void *, s32, s32);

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

static inline void pkt_u64(Pkt *k, s64 v)
{
    pkt_u32(k, (u32)v);
    pkt_u32(k, (u32)(v >> 32));
}
static inline void pkt_tag(Pkt *k, u64 a, u64 b)
{
    pkt_u32(k, (u32)a);
    pkt_u32(k, (u32)(a >> 32));
    pkt_u32(k, (u32)b);
    pkt_u32(k, (u32)((s64)b >> 32));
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
    k->vif = (u32 *)k->p;
    pkt_u32(k, 0x50000000);
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}
static inline void pkt_gifend(Pkt *k)
{
    *k->gif |= (((u64 *)k->p - k->gif) - 2) >> 1;
    { u8 *e = k->p - 4; *k->vif |= (e - (u8 *)k->vif) >> 4; }
}
static inline void pkt_close(Pkt *k)
{
    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
}
static inline void pkt_ref(Pkt *k, u8 *a, s32 n)
{
    { u64 v = (u64)(__SIZE_TYPE__)a << 32; v |= 0x30000000; v |= n; ((u64 *)k->p)[0] = v; }
    ((u64 *)k->p)[1] = 0;
    k->tag = (u64 *)k->p;
    k->p += 16;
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
static inline u64 gs_alpha(s32 abcd, s32 fix) { return (u64)fix << 32 | abcd; }

static inline void touch(Water *w)
{
    w->time = D_003F736C.t;
    if (w->prev) {
        if (w->next)
            w->next->prev = w->prev;
        else
            D_003FB170 = w->prev;
        w->prev->next = w->next;
        w->next = D_003FB16C.w;
        D_003FB16C.w->prev = w;
        D_003FB16C.w = w;
        w->prev = 0;
    }
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline u32 fbits(f32 f) { union { f32 f; u32 u; } b; b.f = f; return b.u; }
static inline void m44_zero(f32 *m) { lib_memset(m, 0, 0x40); }
static inline void m34_zero(M34 *m) { lib_memset(m, 0, sizeof(M34)); }

void water_draw_surface(void *self, Obj *o, s32 itop)
{
    Pkt pkt;
    f32 m[16];
    M34 t;
    Desc *desc = o->desc;
    Water *w;
    s32 alt, a;
    f32 width;

    if (!desc->w) {
        desc->w = FUN_001b8e80(self, o);
        FUN_001b8ef0(self, desc);
    } else {
        touch(desc->w);
    }
    w = desc->w;
    alt = o->flags & 0x1000;
    pkt.p = D_003FAA68;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0, 6);
    AD(0x71001, 0x47);
    a = alt ? D_003F855C : D_003F8558;
    a = (f32)a * 0.5f;
    if (a < 0)
        AD(gs_alpha(0x68, -a), 0x42);
    else
        AD(gs_alpha(0x64, a), 0x42);
    AD(0x61, 0x14);
    AD(alt ? D_003FB158 : D_003FB154, 1);
    pkt_gifend(&pkt);
    pkt_u32(&pkt, itop | 0x04000000);
    pkt_u32(&pkt, 0x6C054000);
    m44_zero(m);
    width = lib_floorf(o->hi.x - o->lo.x + 0.5f);
    m34_zero(&t);
    t.r[0].z = alt ? D_003F8564 : D_003F8560;
    t.r[1].y = 1.0f;
    t.r[2].x = 1.0f;
    t.t.x = lib_floorf(o->lo.x + 0.5f);
    t.t.y = lib_floorf(o->lo.y + 0.5f);
    t.t.z = (f32)o->v30 * 0.25f;
    FUN_00141430(m, &t, D_006BC8B0);
    F(m[0]);
    F(m[1]);
    F(m[2]);
    F(m[3]);
    F(m[4]);
    F(m[5]);
    F(m[6]);
    F(m[7]);
    F(m[8]);
    F(m[9]);
    F(m[10]);
    F(m[11]);
    F(m[12]);
    F(m[13]);
    F(m[14]);
    F(m[15]);
    pkt_tag(&pkt, (u64)0x20AE4000 << 32 | 0x803E, (u64)fbits(width / 30.0f) << 32 | 0x43);
    pkt_u32(&pkt, 0x14000036);
    pkt_align0(&pkt);
    pkt_close(&pkt);
    pkt_ref(&pkt, w->list, 0xA1);
    pkt_ret(&pkt);
    {
        u8 *start = D_003FAA68;

        D_003FAA68 = pkt.p;
        dma_list_add(start, 3, D_003F8598, 0, 0);
    }
    if ((D_003FAA60 & 0x10) && !game_is_paused() && rnd() % 300 == 0) {
        V3 p, hi, v, d;
        f32 r;

        p.x = o->lo.x;
        p.y = o->lo.y;
        p.z = o->lo.z;
        v3_set(&hi, o->hi.x, o->hi.y, o->hi.z);
        v3_set(&d, hi.x - p.x, hi.y - p.y, hi.z - p.z);
        r = rndf();
        v3_set(&v, d.x * r, d.y * r, d.z * r);
        p.x += v.x;
        p.y += v.y;
        p.z = o->lo.z;
        FUN_001bb550(self, &p, 1500.0f, 6.0f);
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        p.z = world_ground_height(self, &p, 6.0f);
        particle_add(D_006BF108, &p, &v, 0.0f);
        p.z += rndf() * 80.0f + 24.0f;
        particle_add(D_006BF0B0, &p, &v, 0.0f);
    }
}
