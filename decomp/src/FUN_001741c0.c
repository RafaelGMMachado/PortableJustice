/* FUN_001741c0: escolhe as quatro luzes mais proximas da caixa de um objeto do cenario e monta no pacote VIF as
 * cores e as posicoes no espaco do objeto. Devolve 1 se alguma luz foi usada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Box { V3 lo, hi; } Box;
typedef struct Pkt { u8 *p; } Pkt;
typedef struct C4 { s16 x, y, z, w; } C4;

typedef struct Light {
    struct Light *next;
    s32 pad4;
    s8 type;
    u8 pad9;
    C4 col;             /* 0x0A */
    C4 col2;            /* 0x12 */
    u8 pad1A[2];
    f32 r;              /* 0x1C */
    f32 k;              /* 0x20 */
    f32 r2;             /* 0x24 */
    f32 k2;             /* 0x28 */
    f32 w;              /* 0x2C */
    V3 pos;             /* 0x30 */
} Light;

typedef struct Obj {
    s32 addr;           /* 0x00 */
    s32 qwc;            /* 0x04 */
    Box box;            /* 0x08 */
    s32 tex;            /* 0x20 */
    u32 flags;          /* 0x24 */
    s32 v28, v2C, v30;  /* 0x28 */
    union {
        s16 id;         /* 0x34 */
        u32 w;          /* bit 16/17: sinal; bit 18: eixo */
        struct { s16 id, c, s; } r;
    } u;
} Obj;

extern void FUN_00172260(Box *, Light **, s32);

static inline void put(Pkt *k, u32 v) { *(*(u32 **)&k->p)++ = v; }

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

static inline void set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline f32 dist2(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline f32 comp(V3 *v, s32 i) { return (&v->x)[i]; }
#define ORDER(v, p) \
    lo = *imin(p, &s.key); \
    s.key = *imax(p, &s.key); \
    v = lo

s32 light_packet_nearest(Pkt *k, Obj *o)
{
    V3 gap;
    Light *list[32];
    union { Box box; V3 mid; Light *best[4]; } u;
    struct { s32 a, key, b, c, d; } s;
    s32 i, first, last, used;
    C4 *col;
    f32 (*m)[4];
    Light *n;

    u.box = o->box;
    FUN_00172260(&u.box, list, 32);
    list[31] = 0;
    s.a = 0x1000001F;
    s.b = 0x1000001F;
    s.c = 0x1000001F;
    s.d = 0x1000001F;
    i = 0;
    if (list[0]) {
        set(&u.mid, (o->box.lo.x + o->box.hi.x) * 0.5f, (o->box.lo.y + o->box.hi.y) * 0.5f,
            (o->box.lo.z + o->box.hi.z) * 0.5f);
        do {
            s32 lo;
            s32 *pa = &s.a, *pb = &s.b, *pc = &s.c, *pd = &s.d;

            s.key = ((s32)dist2(&u.mid, &list[i]->pos) << 7) | i;
            ORDER(s.a, pa);
            ORDER(s.b, pb);
            ORDER(s.c, pc);
            ORDER(s.d, pd);
            i++;
        } while (list[i]);
    }
    u.best[0] = list[s.a & 0x1F];
    u.best[1] = list[s.b & 0x1F];
    u.best[2] = list[s.c & 0x1F];
    u.best[3] = list[s.d & 0x1F];
    put(k, 0x6D048000);
    col = (C4 *)k->p;
    k->p += 0x20;
    put(k, 0x1400000E);
    put(k, 0x6C06C000);
    m = (f32 (*)[4])k->p;
    k->p += 0x60;
    put(k, 0x14000004);
    first = 0;
    last = 3;
    for (i = 0; i < 4 && (n = u.best[i]) != 0; i++) {
        s32 q;

        if (n->w >= 1.0f)
            q = last--;
        else
            q = first++;
        col[q].x = n->col2.x * 0.5f + 0.5f;
        col[q].y = n->col2.y * 0.5f + 0.5f;
        col[q].z = n->col2.z * 0.5f + 0.5f;
        col[q].w = n->col2.w * 0.5f + 0.5f;
        m[0][q] = n->w;
        if (o->flags & 1) {
            s32 ax = (o->u.w >> 18) & 1;
            s32 ay = ax ^ 1;
            f32 x = comp(&n->pos, ax) * 0.25f;
            f32 y = comp(&n->pos, ay) * 0.25f;

            if (o->u.w & 0x10000)
                m[1][q] = -x;
            else
                m[1][q] = x;
            if (o->u.w & 0x20000)
                m[2][q] = -y;
            else
                m[2][q] = y;
        } else {
            f32 co = (f32)o->u.r.c * 0.00003051851f;
            f32 si = (f32)o->u.r.s * 0.00003051851f;

            m[1][q] = (co * n->pos.x + si * n->pos.y) * 0.25f;
            m[2][q] = (-si * n->pos.x + co * n->pos.y) * 0.25f;
        }
        m[3][q] = n->pos.z * 0.25f;
        m[4][q] = n->r2 * n->r2 * 0.0625f;
        m[5][q] = -n->k2 * 16.0f;
    }
    for (i = first; i <= last; i++) {
        col[i].x = 0;
        col[i].y = 0;
        col[i].z = 0;
        col[i].w = 0;
        m[0][i] = 1.0f;
        m[1][i] = 0.0f;
        m[2][i] = 0.0f;
        m[3][i] = 0.0f;
        m[4][i] = 0.0f;
        m[5][i] = 0.0f;
    }
    used = 1;
    if (!first)
        used = last != 3;
    return used;
}
