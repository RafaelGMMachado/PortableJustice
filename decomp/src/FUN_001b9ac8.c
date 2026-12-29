/* FUN_001b9ac8: desenha um objeto do cenario que tem modelo proprio: na primeira vez carrega modelo, material e
 * animacao pelo nome; acha (ou abre) a animacao entre as 64 compartilhadas, monta a matriz e a luz e envia.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8530, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct C4 { u16 r, g, b, a; } C4;

typedef struct Model {
    char p0[0x48];
    u16 f48;            /* 0x48 */
    char p4A[6];
    u64 alpha;          /* 0x50 */
} Model;

typedef struct Def {
    char name[0x50];    /* 0x00 */
    char model[0x50];   /* 0x50 */
    Model *mdl;         /* 0xA0 */
    void *mat;          /* 0xA4 */
    void *anim;         /* 0xA8 */
    s32 flags;          /* 0xAC */
} Def;

typedef struct Pool {
    s32 f0;
    s8 count;           /* 0x04 */
    s8 max;
    u16 flags;
    void *def;          /* 0x08 */
    char pC[0x24];
} Pool;                 /* 0x30 */

typedef struct Obj {
    Def *def;           /* 0x00 */
    Pool *pool;         /* 0x04 */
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
    u32 *vif;   /* 0xC */
} Pkt;

extern struct { u8 *p; } D_003FAA68;
extern f32 D_003F8530;
extern const char D_003F8568[], D_003F8570[], D_003F85A0[], D_003F85A8[];
extern C4 D_003F85B0[];
extern Pool D_006BF160[];
extern V4 D_006BC8B0[];

extern void *FUN_001068b8(Pool *, void *, s32, f32, f32, f32, f32, f32);
extern void FUN_00106d38(Pool *);
extern void FUN_00107fc8(Pkt *, Pool *);
extern s32 dma_list_add(u8 *, s32, void *, s32, s32);
extern void FUN_001725d8(void);
extern void FUN_001726d8(C4 *);
extern void FUN_00172898(void);
extern void FUN_001736a8(Pkt *, V3 *);
extern void FUN_00173cb0(Pkt *);
extern void FUN_00173da0(Pkt *);
extern void FUN_00173e90(Pkt *, V3 *, f32);
extern void *lump_get_entry(const char *, const char *, s32);
extern void FUN_0017d720(Pkt *, Model *, s64, s32);
extern char *lib_strchr(const char *, s32);
extern char *lib_strcpy(char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);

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

#define pkt u.d.k
#define pos u.d.v

void world_object_draw(void *self, Obj *o, s32 itop)
{
    union { /* os nomes e o pacote dividem a mesma regiao da pilha */
        struct { char path[0xA0]; char name[0xA0]; char file[0xA0]; } s;
        struct { Pkt k; V3 v; s32 pad; C4 col; } d;
    } u;
    Def *def = o->def;
    Pool *pool;
    Model *mdl;
    s32 i;

    if (!def->mdl) {
        lib_sprintf(u.s.path, D_003F8570, def);
        lib_strcpy(u.s.name, def->model);
        if (lib_strchr(u.s.name, '_')) {
            *lib_strchr(u.s.name, '_') = 0;
            def->flags |= 0x10;
        }
        lib_sprintf(u.s.file, D_003F85A0, u.s.name);
        def->mdl = lump_get_entry(u.s.path, u.s.file, 1);
        lib_sprintf(u.s.file, D_003F8568, u.s.name);
        def->mat = lump_get_entry(u.s.path, u.s.file, 1);
        lib_sprintf(u.s.file, D_003F85A8, u.s.name);
        def->anim = lump_get_entry(u.s.path, u.s.file, 1);
    }
    pool = 0;
    if (def->anim) {
        if (!o->pool) {
            for (i = 0; i < 64; i++) {
                Pool *p = &D_006BF160[i];
                if (!p->count) {
                    FUN_001068b8(p, def->anim, 1, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                    FUN_00106d38(p);
                }
                if (p->def == def->anim) {
                    o->pool = p;
                    break;
                }
            }
        }
        if (o->pool)
            pool = o->pool;
    }
    mdl = def->mdl;
    pkt.p = D_003FAA68.p;
    pkt_begin(&pkt);
    pkt_u32(&pkt, 0x11000000);
    pkt_alignC(&pkt);
    pkt_u32(&pkt, 0x50000005);
    pkt_gif(&pkt);
    AD(0, 0x3F);
    AD(0, 6);
    AD(mdl->alpha, 0x42);
    AD(0x507F5, 0x47);
    pkt_gifend(&pkt);
    pos.x = (f32)o->v28 * 0.25f;
    pos.y = (f32)o->v2C * 0.25f;
    pos.z = (f32)o->v30 * 0.25f;
    pkt_u32(&pkt, 0x6C04C000);
    if (o->flags & 1) {
        u16 ax = ((o->u.w >> 18) & 1);
        s32 ay = ((o->u.w >> 18) & 1) ^ 1;

        if (o->u.w & 0x10000) {
            F(-D_006BC8B0[ax].x);
            F(-D_006BC8B0[ax].y);
            F(-D_006BC8B0[ax].z);
            F(-D_006BC8B0[ax].w);
        } else {
            F(D_006BC8B0[ax].x);
            F(D_006BC8B0[ax].y);
            F(D_006BC8B0[ax].z);
            F(D_006BC8B0[ax].w);
        }
        if (o->u.w & 0x20000) {
            F(-D_006BC8B0[ay].x);
            F(-D_006BC8B0[ay].y);
            F(-D_006BC8B0[ay].z);
            F(-D_006BC8B0[ay].w);
        } else {
            F(D_006BC8B0[ay].x);
            F(D_006BC8B0[ay].y);
            F(D_006BC8B0[ay].z);
            F(D_006BC8B0[ay].w);
        }
    } else {
        f32 c = (f32)o->u.r.c * 0.00003051851f;
        f32 s = (f32)o->u.r.s * 0.00003051851f;

        F(c * D_006BC8B0[0].x + s * D_006BC8B0[1].x);
        F(c * D_006BC8B0[0].y + s * D_006BC8B0[1].y);
        F(c * D_006BC8B0[0].z + s * D_006BC8B0[1].z);
        F(c * D_006BC8B0[0].w + s * D_006BC8B0[1].w);
        if (o->flags & 0x40) {
            F(s * D_006BC8B0[0].x - c * D_006BC8B0[1].x);
            F(s * D_006BC8B0[0].y - c * D_006BC8B0[1].y);
            F(s * D_006BC8B0[0].z - c * D_006BC8B0[1].z);
            F(s * D_006BC8B0[0].w - c * D_006BC8B0[1].w);
        } else {
            f32 n = -s;

            F(n * D_006BC8B0[0].x + c * D_006BC8B0[1].x);
            F(n * D_006BC8B0[0].y + c * D_006BC8B0[1].y);
            F(n * D_006BC8B0[0].z + c * D_006BC8B0[1].z);
            F(n * D_006BC8B0[0].w + c * D_006BC8B0[1].w);
        }
    }
    F(D_006BC8B0[2].x);
    F(D_006BC8B0[2].y);
    F(D_006BC8B0[2].z);
    F(D_006BC8B0[2].w);
    F(D_006BC8B0[3].x + D_006BC8B0[0].x * pos.x + D_006BC8B0[1].x * pos.y + D_006BC8B0[2].x * pos.z);
    F(D_006BC8B0[3].y + D_006BC8B0[0].y * pos.x + D_006BC8B0[1].y * pos.y + D_006BC8B0[2].y * pos.z);
    F(D_006BC8B0[3].z + D_006BC8B0[0].z * pos.x + D_006BC8B0[1].z * pos.y + D_006BC8B0[2].z * pos.z);
    F(D_006BC8B0[3].w + D_006BC8B0[0].w * pos.x + D_006BC8B0[1].w * pos.y + D_006BC8B0[2].w * pos.z);
    pkt_u32(&pkt, itop | 0x04000000);
    pkt_u32(&pkt, 0x14000002);
    if (def->flags & 4)
        FUN_001725d8();
    if (def->flags & 1) {
        FUN_001736a8(&pkt, &pos);
    } else if (def->flags & 2) {
        FUN_00173da0(&pkt);
    } else if (def->flags & 8) {
        u.d.col = D_003F85B0[0];
        FUN_001726d8(&u.d.col);
        FUN_00173cb0(&pkt);
    } else {
        FUN_00173e90(&pkt, &pos, D_003F8530);
    }
    if (def->flags & 9)
        FUN_00172898();
    pkt_align0(&pkt);
    pkt_close(&pkt);
    if (!pool) {
        pkt_dma(&pkt, 0x1400001E);
    } else {
        FUN_00107fc8(&pkt, pool);
        pkt_dma(&pkt, 0x1400000C);
    }
    FUN_0017d720(&pkt, mdl, -1, 0);
    pkt_ret(&pkt);
    {
        u8 *start = D_003FAA68.p;
        D_003FAA68.p = pkt.p;
        dma_list_add(start, (s32)((u64)(mdl->f48 & 8) >> 1), def->mat, 0, 0);
    }
}
