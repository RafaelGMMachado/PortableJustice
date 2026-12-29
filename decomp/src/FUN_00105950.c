/* FUN_00105950: mistura (blend) das animações de um conjunto de Owner (arg0) num buffer de pose
 * para a VU0, escolhendo um buffer da lista LRU */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Quat { f32 x, y, z, w; } Quat;
typedef struct Track {
    s16 tpos;       /* 0x0 */
    s16 trot;       /* 0x2 */
    Vec3 pos;       /* 0x4 */
    Vec3 dpos;      /* 0x10 */
    Quat rot;       /* 0x1c */
    Quat drot;      /* 0x2c */
} Track;
typedef struct State {
    char p0[0x1c];
    Track track[1];     /* 0x1c */
} State;
typedef struct Anim {
    s32 count;      /* 0x0 */
    char p4[8];
    u64 *tab;       /* 0xC */
    s8 *idx;        /* 0x10 */
    char p14[0x34];
    u64 mask;       /* 0x48 */
} Anim;
typedef struct Owner {
    Anim *anim;     /* 0x0 */
    State *state;   /* 0x4 */
    f32 w8;         /* 0x8 */
    char pc[4];
    f32 w10;        /* 0x10 */
    char p14[4];
    f32 time;       /* 0x18 */
    u16 flags;      /* 0x1c */
    char p1e[2];
} Owner;
typedef struct Blend Blend;
typedef struct Buf Buf;
struct Buf {
    char p0[4];
    u32 tag;            /* 0x4 */
    s16 cnt;            /* 0x8 */
    char pa[6];
    u8 data[0x600];     /* 0x10 */
    Blend *owner;       /* 0x610 */
    Buf *prev;          /* 0x614 */
    Buf *next;          /* 0x618 */
    s32 stamp;          /* 0x61C */
};
struct Blend {
    Buf *buf;       /* 0x0 */
    s8 count;       /* 0x4 */
    char p5[3];
    Owner o[1];     /* 0x8 */
};
typedef struct Out {
    Quat q;
    Vec3 p;
    f32 pad;
} Out;

typedef struct Pack { u64 q[3]; } Pack;
typedef struct PackS { s16 v[12]; } PackS;
typedef struct Ref { Buf *p; } Ref;
extern Ref D_003FA910;
extern Ref D_003FA90C;
extern s32 D_003F7370;
extern Buf D_004BF300;
typedef struct PtrRef { u8 *p; } PtrRef;
extern PtrRef D_003FAA68;

extern void anim_update_pose(Owner *o);
extern s32 FUN_00104e78(void *p);
extern f32 FUN_00141158(f32 a, f32 b, f32 c, f32 d, f32 e);
extern void FUN_00142bb0(Quat *q);
extern f32 sqrtf(f32);

static inline f32 FMin(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}
static inline f32 FMax(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}

static inline void QSet(Quat *q, f32 w, f32 x, f32 y, f32 z)
{
    q->x = x; q->y = y; q->z = z; q->w = w;
}
static inline void QScale(Quat *r, Quat *q, f32 s)
{
    QSet(r, q->w * s, q->x * s, q->y * s, q->z * s);
}
static inline void QAdd(Quat *r, Quat *a, Quat *b)
{
    QSet(r, a->w + b->w, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* No EE, dividir por zero dá o maior float; no PC, infinito. */
#ifdef __mips__
#define INVERSE(x) (1.0f / (x))
#else
static inline f32 INVERSE(f32 x) { return x != 0.0f ? 1.0f / x : 3.4028235e38f; }
#endif

static inline void QNorm(Quat *q)
{
    f32 inv = INVERSE(sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z));
    q->w = q->w * inv;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
}

/* O endereço do elemento tem de ser argumento de um inline: assim i*24 é refeito a cada gravação. */
static inline void PackSet(PackS *d, s32 i, s32 v)
{
    d->v[i] = v;
}
/* p recebe dois valores: o otimizador de laços não troca tab[m] por um ponteiro corrente. */
static inline u64 *TabAt(u64 *t, s32 i)
{
    u64 *p = t;
    p += i;
    return p;
}
#ifdef __mips__
/* Manda um osso (matriz de base compactada + pose) para a VU0 e inicia o microprograma 0x20. */
static inline void VuLoad(u64 *src, Out *p, s32 k3)
{
    u64 v;
    asm volatile("ld %0,0(%1)\n"
        "lqc2 $vf5,0(%2)\n"
        "pextlh %0,%0,$0\n"
        "lqc2 $vf12,16(%2)\n"
        "psraw %0,%0,10\n"
        "qmtc2.ni %0,$vf10\n"
        "ctc2.ni %3,$vi1\n"
        "vcallms 0x20\n"
        : "=r"(v) : "r"(src), "r"(p), "r"(k3));
}
/* Lê a matriz 3x4 calculada e grava em s16. */
static inline void VuStore(Pack *d)
{
    u64 r = 0;
    asm volatile("qmfc2.i %0,$vf25\n"
        "ppach %0,$0,%0\n"
        "sd %0,0(%1)\n"
        "qmfc2.i %0,$vf26\n"
        "ppach %0,$0,%0\n"
        "sd %0,8(%1)\n"
        "qmfc2.i %0,$vf27\n"
        "ppach %0,$0,%0\n"
        "sd %0,16(%1)\n"
        : "+r"(r) : "r"(d) : "memory");
}
#else
/* Fora do EE, os dois microprogramas são funções nativas (port/game/pose.cpp). */
extern void pose_start(void);                                         /* 0x10 */
extern void pose_bone(const u64 *base, const Out *pose, s32 parent, s16 *matrix);  /* 0x20 */
#endif

void anim_blend_poses(Blend *bl, s32 fallback)
{
    Quat xa;    /* xa, xb e xc: sem uso, só ocupam o quadro como no original */
    Out out[64];
    Quat xb, xc;
    Out *po;
    Quat q0, q1, q2, q3, q4;
    Buf *b;
    Owner *o;
    s32 i, j, m, n, cnt;
    u64 mask;
    f32 time, time2, w, dt, dt2;

    Buf *tail;
    State *st, *st2;
    b = D_003FA910.p;
    tail = D_003FA90C.p;
    if (b != tail) {
        s32 lim = D_003F7370 - 3;
        for (; b != tail; b = b->next) {
            if (b->stamp < lim)
                break;
        }
    }
    if (b == tail) {
        if (fallback != 0) {
            bl->buf = 0;
            return;
        }
        bl->buf = &D_004BF300;
    } else {
        bl->buf = b;
    }

    cnt = bl->count;
    if (cnt == 0) {
        bl->buf = 0;
        return;
    }
    i = cnt - 1;
    mask = -1;
    if (i >= 0) {
        do {
            if (!(FMin(bl->o[i].w8, bl->o[i].w10) >= 1.0f) || !(bl->o[i].time >= 0.0f)
                || (mask &= bl->o[i].anim->mask, mask != 0)) {
                i--;
            } else
                break;
        } while (i >= 0);
    }
    if (i < 0) {
        bl->buf = 0;
        return;
    }

    if (bl->buf->owner != 0)
        bl->buf->owner->buf = 0;
    bl->buf->owner = bl;
    {
        Buf *bb = bl->buf;
        if (bb->next != 0) {
            if (bb->prev != 0)
                bb->prev->next = bb->next;
            else
                D_003FA910.p = bb->next;
            bb->next->prev = bb->prev;
            bb->prev = D_003FA90C.p;
            D_003FA90C.p->next = bb;
            D_003FA90C.p = bb;
            bb->next = 0;
        }
    }

    po = out;
    o = &bl->o[i];
    n = o->anim->count;
    anim_update_pose(o);
    st = o->state;
    time = o->time;
    for (j = 0; j < n; j++) {
        QScale(&q1, &st->track[j].drot, time - (f32)st->track[j].trot);
        QAdd(&q0, &st->track[j].rot, &q1);
        po[j].q = q0;
        if (j == 0 && (o->flags & 0x4000))
            FUN_00104e78(&po[0]);
        dt = time - (f32)st->track[j].tpos;
        if (j != 0 || !(o->flags & 0x800)) {
            po[j].p.x = st->track[j].pos.x + st->track[j].dpos.x * dt;
            po[j].p.y = st->track[j].pos.y + st->track[j].dpos.y * dt;
        } else {
            po[0].p.x = 0;
            po[0].p.y = 0;
        }
        po[j].p.z = st->track[j].pos.z + st->track[j].dpos.z * dt;
    }

    for (i = i + 1; i < bl->count; i++) {
        Owner *oo = &bl->o[i];
        o = oo;
        time2 = oo->time;
        if (time2 < 0.0f)
            continue;
        w = FMin(oo->w8, oo->w10);
        w = FMin(FMax(w, 0.0f), 1.0f);
        if (oo->flags & 0x100)
            w = FUN_00141158(w, 0.0f, 1.0f, 0.0f, 0.0f);
        if (w < 0.001f)
            continue;
        anim_update_pose(oo);
        st2 = oo->state;
        for (j = 0; j < n; j++) {
            f32 iw;
            if ((s32)((oo->anim->mask >> j) & 1) != 0)
                continue;
            q0.x = 0.0f;
            q0.y = 0.0f;
            q0.z = 0.0f;
            q0.w = 0.0f;
            QScale(&q2, &st2->track[j].drot, time2 - (f32)st2->track[j].trot);
            QAdd(&q1, &st2->track[j].rot, &q2);
            q0 = q1;
            if (j == 0 && (oo->flags & 0x4000))
                FUN_00104e78(&q0);
            q1 = po[j].q;
            {
                f32 c = (q1.w - q0.w) * (q1.w - q0.w) + (q1.x - q0.x) * (q1.x - q0.x)
                      + (q1.y - q0.y) * (q1.y - q0.y) + (q1.z - q0.z) * (q1.z - q0.z);
                f32 a = (q1.w + q0.w) * (q1.w + q0.w) + (q1.x + q0.x) * (q1.x + q0.x)
                      + (q1.y + q0.y) * (q1.y + q0.y) + (q1.z + q0.z) * (q1.z + q0.z);
                if (a < c) {
                    QSet(&q2, -q0.w, -q0.x, -q0.y, -q0.z);
                    q0 = q2;
                }
            }
            while (q0.w - q1.w > 3.1415927f)
                q0.w -= 6.2831855f;
            while (q1.w - q0.w < -3.1415927f)
                q0.w += 6.2831855f;
            iw = 1.0f - w;
            QScale(&q3, &q1, iw);
            QScale(&q4, &q0, w);
            QAdd(&q2, &q3, &q4);
            po[j].q = q2;
            dt2 = time2 - (f32)st2->track[j].tpos;
            if (j != 0 || !(oo->flags & 0x800)) {
                po[j].p.x = po[j].p.x * iw + (st2->track[j].pos.x + st2->track[j].dpos.x * dt2) * w;
                po[j].p.y = po[j].p.y * iw + (st2->track[j].pos.y + st2->track[j].dpos.y * dt2) * w;
            } else {
                po[0].p.x = po[0].p.x * iw;
                po[0].p.y = po[0].p.y * iw;
            }
            po[j].p.z = po[j].p.z * (1.0f - w) + (st2->track[j].pos.z + st2->track[j].dpos.z * dt2) * w;
        }
    }

    b = bl->buf;
    b->cnt = n;
    {
        u32 tag;
        tag = ((n * 3 + 1) << 16) | 0x01008000;
        *(u8 **)&q0 = D_003FAA68.p;
        tag |= 0x0C000000;
        tag |= 0x60000000;
        b->tag = tag;
    }
    {
        s8 *idx = o->anim->idx;
        u64 *tab = o->anim->tab;
        Pack *dst;
#ifdef __mips__
        asm volatile("vcallms 0x10");
#else
        pose_start();
#endif
        dst = (Pack *)b->data;
        FUN_00142bb0(&po[0].q);
        for (m = 0; m < n; m++) {
#ifdef __mips__
            VuLoad(TabAt(tab, m), &po[m], idx[m] * 3);
            QNorm(&po[m + 1].q);    /* o osso seguinte, enquanto a VU0 trabalha; no último lê além de n, como o original */
            VuStore(&dst[m]);
#else
            pose_bone(TabAt(tab, m), &po[m], idx[m] * 3, ((PackS *)dst)[m].v);
            if (m + 1 < n)          /* com 64 ossos, o seguinte ao último ficaria fora de out */
                QNorm(&po[m + 1].q);
#endif
        }
        if (m < 0x40) {
            PackSet(&((PackS *)dst)[m], 0, 0);
            PackSet(&((PackS *)dst)[m], 1, 0);
            PackSet(&((PackS *)dst)[m], 2, 0);
            PackSet(&((PackS *)dst)[m], 3, 0);
            PackSet(&((PackS *)dst)[m], 4, 0);
            PackSet(&((PackS *)dst)[m], 5, 0);
            PackSet(&((PackS *)dst)[m], 6, 0);
            PackSet(&((PackS *)dst)[m], 7, 0);
            PackSet(&((PackS *)dst)[m], 8, 0);
            PackSet(&((PackS *)dst)[m], 9, 0);
            PackSet(&((PackS *)dst)[m], 10, 0);
            PackSet(&((PackS *)dst)[m], 11, 0);
        }
    }
}
