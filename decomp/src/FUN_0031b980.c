/* FUN_0031b980: passa todos os vertices da malha (cols x rows), quatro a quatro, por um microprograma da VU0 com a
 * matriz `m` (4 linhas de 3 floats) e grava tres s16 por vertice em +0x26. O resultado de um grupo so sai na chamada
 * seguinte, por isso dois bancos de registradores se alternam (A: vf1-4, B: vf5-8). */
#include "../include/common.h"
#include "../include/ee_vu0.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V4 { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct I4 { s32 x, y, z, w; } __attribute__((aligned(16))) I4;
typedef struct Vtx {
    char p0[0x26];
    s16 x, y, z;
    char p1[4];
} Vtx;
typedef struct Grid {
    char p0[0x39C];
    Vtx *vtx;
    char p1[8];
    u32 cols;
    u32 rows;
} Grid;

asm(".extern D_003F9EA0, 4");
/* banco usado pelo proximo grupo: 0 = A, 1 = B */
extern s32 D_003F9EA0;

#ifdef __mips__
#define LQC2_4(a, b, c, d, p0, p1, p2, p3) asm volatile( \
    "lqc2 $vf" #a ",0(%0)\n" "lqc2 $vf" #b ",0(%1)\n" "lqc2 $vf" #c ",0(%2)\n" "lqc2 $vf" #d ",0(%3)\n" \
    : : "r"(p0), "r"(p1), "r"(p2), "r"(p3))
#define SQC2(n, m) asm volatile("sqc2 $vf" #n ",%0" : "=m"(m))
#define CALLMS(a) asm volatile("vcallms " #a)
#define SYNC() asm volatile("qmtc2.i $0,$vf0")
#else
#define LQC2_4(a, b, c, d, p0, p1, p2, p3) (vu0_load(a, p0), vu0_load(b, p1), vu0_load(c, p2), vu0_load(d, p3))
#define SQC2(n, m) vu0_store(n, &(m))
#define CALLMS(a) vu0_start(a)
#define SYNC()
#endif

static inline void load_matrix(V3 *m)
{
    V4 a = (V4){ m[0].x, m[0].y, m[0].z, 0.0f };
    V4 b = (V4){ m[1].x, m[1].y, m[1].z, 0.0f };
    V4 c = (V4){ m[2].x, m[2].y, m[2].z, 0.0f };
    V4 d = (V4){ m[3].x, m[3].y, m[3].z, 0.0f };

    LQC2_4(27, 28, 29, 30, &a, &b, &c, &d);
}
static inline void load(Vtx *a, Vtx *b, Vtx *c, Vtx *d, s32 sel)
{
    if (sel == 0)
        LQC2_4(1, 2, 3, 4, a, b, c, d);
    else
        LQC2_4(5, 6, 7, 8, a, b, c, d);
}
static inline void run(s32 sel)
{
    if (sel == 0)
        CALLMS(0xE38);
    else
        CALLMS(0xED8);
    D_003F9EA0 = !sel;
}
static inline void put(Vtx *v, I4 *n)
{
    v->x = n->x;
    v->y = n->y;
    v->z = n->z;
}
static inline void store(Vtx *a, Vtx *b, Vtx *c, Vtx *d)
{
    I4 t[4];

    if (D_003F9EA0 == 0) {
        SQC2(1, t[0]);
        SQC2(2, t[1]);
        SQC2(3, t[2]);
        SQC2(4, t[3]);
    } else {
        SQC2(5, t[0]);
        SQC2(6, t[1]);
        SQC2(7, t[2]);
        SQC2(8, t[3]);
    }
    put(a, &t[0]);
    put(b, &t[1]);
    put(c, &t[2]);
    put(d, &t[3]);
}

void FUN_0031b980(Grid *g, V3 *m)
{
    Vtx *out; /* grupo cujo resultado sai agora: quatro vertices atras de `in` */
    Vtx *in;
    u32 i;

    out = g->vtx;
    in = out;
    load_matrix(m);
    load(in, in + 1, in + 2, in + 3, D_003F9EA0);
    run(D_003F9EA0);
    /* `for`/`while` repetem o teste antes do laco; o original salta para um teste unico */
    i = 4;
    goto test;
body:
    in = g->vtx + i;
    out = g->vtx + (i - 4);
    load(in, in + 1, in + 2, in + 3, D_003F9EA0);
    run(D_003F9EA0);
    store(out, out + 1, out + 2, out + 3);
    i += 4;
test:
    if (i < g->cols * g->rows)
        goto body;
    out += 4;
    run(D_003F9EA0);
    SYNC();
    store(out, out + 1, out + 2, out + 3);
}
