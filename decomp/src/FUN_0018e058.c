#include "../include/common.h"
#include "../include/ee_abi.h"

/* FUN_0018e058: poe posicao, direcao e volume na fila circular de 128 entradas do canal h. */

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z, w; } Ent;
typedef struct {
    Ent e[128];             /* 0x000 */
    s16 id;                 /* 0x400 */
    u16 seq;                /* 0x402 */
    u8 rd;                  /* 0x404 */
    u8 wr;
    u8 pad[10];
} H;

extern H D_00657480[];

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

void FUN_0018e058(s32 h, BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), f32 vol)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    H *p;
    H *base;
    V3 *d = &dir;
    s32 i;

    if (h == 0)
        return;
    base = D_00657480;
    i = h & 0xFF;
    if (D_00657480[i].id != h)
        return;
    p = base + i;
    if (((p->wr + 1) & 0x7F) == p->rd || ((p->wr + 2) & 0x7F) == p->rd)
        return;
    p->e[p->wr].x = pos.x * 2.0f;
    p->e[p->wr].y = pos.y * 2.0f;
    p->e[p->wr].z = pos.z * 2.0f;
    p->e[p->wr].w = p->seq + 1;
    p->wr = (p->wr + 1) & 0x7F;
    p->e[p->wr].x = d->x * 2.0f;
    p->e[p->wr].y = d->y * 2.0f;
    p->e[p->wr].z = d->z * 2.0f;
    vol = fmax_(fmin_(vol, 0.4999f), 0.0f) * 0.65f;
    p->e[p->wr].w = vol * 255.0f;
    p->wr = (p->wr + 1) & 0x7F;
}
