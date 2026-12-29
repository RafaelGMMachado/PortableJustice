/* FUN_0031a6b8: percorre a malha (cols x rows) com a VU0 (o calculo exato fica nos microprogramas); linhas i e i+2 vao intercaladas e o
 * resultado e gravado quatro colunas atras. Alternam-se dois bancos de registradores (A: vf5-7, B: vf12-14). */
#include "../include/common.h"
#include "../include/ee_vu0.h"

#ifdef __mips__
#define FREG(n) asm("$f" #n)
#else
#define FREG(n)
#endif

typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct Vq { f32 v[4]; } __attribute__((aligned(16))) Vq;
/* vertice da malha: 48 bytes, normal nos 16 primeiros */
typedef struct Vtx { f32 x, y, z, w; f32 rest[8]; } Vtx;
typedef struct Grid {
    char p0[0x39C];
    Vtx *vtx;
    char p1[8];
    u32 cols;
    u32 rows;
    char p2[4];
    f32 sx, sy, sz;
} Grid;

asm(".extern D_003F9E9C, 4");
extern struct { s32 v; } D_003F9E9C;
/* enderecos dos dois microprogramas na memoria da VU0 */
asm("D_vu0_0 = 0");
extern char D_vu0_0[];
extern char D_190[];

#ifdef __mips__
#define CLOB "$8", "$9", "$10", "$11", "$12", "$13", "$14"

/* seis primeiras colunas: duas linhas intercaladas */
#define LOAD_FIRST(p, q) asm volatile( \
    "lq $8,0(%0)\n" "lq $9,0(%1)\n" \
    "pextlw $10,$9,$8\n" "pextuw $11,$9,$8\n" "pextlw $12,$8,$9\n" "pextuw $13,$8,$9\n" \
    "pcpyld $14,$12,$12\n" "pcpyud $12,$12,$12\n" "pcpyld $13,$13,$13\n" "pcpyud $8,$10,$10\n" \
    "qmtc2.i $10,$vf2\n" "qmtc2.ni $8,$vf3\n" "qmtc2.ni $11,$vf4\n" \
    "qmtc2.ni $14,$vf9\n" "qmtc2.ni $12,$vf10\n" "qmtc2.ni $13,$vf11\n" \
    : : "r"(p), "r"(q) : CLOB)
#define LOAD3(p, q, a, b, c) asm volatile( \
    "lq $8,0(%0)\n" "lq $9,0(%1)\n" \
    "ppacw $10,$9,$8\n" "pexcw $11,$10\n" "pextlw $9,$9,$8\n" "pcpyld $8,$11,$8\n" \
    "qmtc2.ni $8,$vf" #a "\n" "qmtc2.ni $9,$vf" #b "\n" "qmtc2.ni $11,$vf" #c "\n" \
    : : "r"(p), "r"(q) : "$8", "$9", "$10", "$11", "$12")
#define STORE3(p, q, a, b, c) asm volatile( \
    "qmfc2.ni $8,$vf" #a "\n" "qmfc2.ni $9,$vf" #b "\n" "qmfc2.ni $10,$vf" #c "\n" \
    "pextlw $12,$9,$8\n" "pextlw $14,$10,$10\n" "pcpyld $8,$14,$12\n" "sq $8,0(%0)\n" \
    "pcpyud $9,$12,$14\n" "sq $9,0(%1)\n" \
    : : "r"(p), "r"(q) : CLOB)
#define CALLMS(a) asm volatile("vcallms " #a : : : "memory")
#define CALL_SEL(a0, a1, sel) asm volatile( \
    "movz $8,%0,%2\n" "movn $8,%1,%2\n" "ctc2.ni $8,$vi27\n" "vnop\n" "vnop\n" "vcallmsr $vi27\n" \
    : : "r"(a0), "r"(a1), "r"(sel) : "$8", "memory")
#define SYNC() asm volatile("qmtc2.i $0,$vf0")
#define SQC2(n, m) asm volatile("sqc2 $vf" #n ",%0" : "=m"(m))
#define LQC2_3(a, b, c) asm volatile("lqc2 $vf1,0(%0)\n" "lqc2 $vf16,0(%1)\n" "lqc2 $vf31,0(%2)\n" : : "r"(a), "r"(b), "r"(c))
#else
#define LOAD_FIRST(p, q) vu0_first(p, q)
#define LOAD3(p, q, a, b, c) vu0_load3(p, q, a, b, c)
#define STORE3(p, q, a, b, c) vu0_store3(p, q, a, b, c)
#define CALLMS(a) vu0_start(a)
#define CALL_SEL(a0, a1, sel) vu0_start((sel) ? 0x190 : 0)
#define SYNC()
#define SQC2(n, m) vu0_store(n, &(m))
#define LQC2_3(a, b, c) (vu0_load(1, a), vu0_load(16, b), vu0_load(31, c))
#endif
#define LOAD_A(p, q) LOAD3(p, q, 5, 6, 7)
#define LOAD_B(p, q) LOAD3(p, q, 12, 13, 14)
#define STORE_A(p, q) STORE3(p, q, 5, 6, 7)
#define STORE_B(p, q) STORE3(p, q, 12, 13, 14)

static inline void load(Vtx *p, Vtx *q, s32 sel)
{
    if (sel == 0)
        LOAD_A(p, q);
    else
        LOAD_B(p, q);
}
static inline void run(s32 sel)
{
    CALL_SEL((s32)((__PTRDIFF_TYPE__)D_vu0_0 >> 3), (s32)((__PTRDIFF_TYPE__)D_190 >> 3), sel);
    D_003F9E9C.v = !sel;
}
static inline void store(Vtx *p, Vtx *q)
{
    if (D_003F9E9C.v == 0)
        STORE_A(p, q);
    else
        STORE_B(p, q);
}
/* ultima coluna: so as componentes xyz, sem tocar no w */
static inline void finish(Vtx *p, Vtx *q, Vq *t, s32 sel)
{
    SYNC();
    if (sel == 1) {
        SQC2(5, t[0]);
        SQC2(6, t[1]);
        SQC2(7, t[2]);
    } else {
        SQC2(12, t[0]);
        SQC2(13, t[1]);
        SQC2(14, t[2]);
    }
    p->x = t[0].v[0];
    p->y = t[1].v[0];
    p->z = t[2].v[0];
    q->x = t[0].v[1];
    q->y = t[1].v[1];
    q->z = t[2].v[1];
}
static inline void finish2(Vtx *p, Vtx *q, Vq *t)
{
    SYNC();
    if (D_003F9E9C.v == 1) {
        SQC2(5, t[0]);
        SQC2(6, t[1]);
        SQC2(7, t[2]);
    } else {
        SQC2(12, t[0]);
        SQC2(13, t[1]);
        SQC2(14, t[2]);
    }
    p->x = t[0].v[0];
    p->y = t[1].v[0];
    p->z = t[2].v[0];
    q->x = t[0].v[1];
    q->y = t[1].v[1];
    q->z = t[2].v[1];
}

void FUN_0031a6b8(Grid *g)
{
    V4 h;
    V4 h2;
    union { V4 h3; Vq t[4]; } u;
    u32 i, k;
    u32 n;
    Vtx *p, *q;

    {
        register f32 x FREG(1);
        register f32 y FREG(2);
        f32 z;

        x = g->sx;
        y = g->sy;
        z = g->sz;
        u.h3.z = z * 2.0f;
        u.h3.x = x * 2.0f;
        u.h3.y = y * 2.0f;
        u.h3.w = z * 2.0f;
    }
    h2 = u.h3;
    h = h2;
    {
        V4 *quarter = (V4 *)&u.t[1];
        register f32 one FREG(3);
        f32 ix, iy, iz, iw;

        one = 1.0f;
        ix = one / h.x;
        iy = one / h.y;
        iz = one / h.z;
        iw = one / h.w;
        ((V4 *)&u.t[1])->x = h.x * 0.25f;
        ((V4 *)&u.t[1])->y = h.y * 0.25f;
        ((V4 *)&u.t[1])->z = h.z * 0.25f;
        ((V4 *)&u.t[1])->w = h.w * 0.25f;
        ((V4 *)&u.t[2])->x = ix;
        ((V4 *)&u.t[2])->y = iy;
        ((V4 *)&u.t[2])->z = iz;
        ((V4 *)&u.t[2])->w = iw;
        quarter[2].x = one;
        quarter[2].y = one;
        quarter[2].z = one;
        quarter[2].w = one;
        LQC2_3(&u.t[1], &u.t[2], &u.t[3]);
    }
    for (i = 0; i < g->rows - 2; i++) {
        p = g->vtx + i * g->cols;
        q = g->vtx + (i + 2) * g->cols;
        D_003F9E9C.v = 0;
        LOAD_FIRST(p, q);
        p += 2;
        q += 2;
        LOAD_A(p, q);
        p += 2;
        q += 2;
        CALLMS(0x0);
        D_003F9E9C.v = 1;
        for (k = 4; k < g->cols - 2; k += 4) {
            s32 f;

            LOAD_B(p, q);
            CALLMS(0x190);
            f = !D_003F9E9C.v;
            D_003F9E9C.v = f;
            STORE_A(p - 4, q - 4);
            p += 2;
            q += 2;
            LOAD_A(p, q);
            CALLMS(0x0);
            f = !f;
            D_003F9E9C.v = f;
            STORE_B(p - 4, q - 4);
            p += 2;
            q += 2;
        }
        if (k == g->cols - 2) {
            s32 f;

            LOAD_B(p, q);
            CALLMS(0x190);
            f = !D_003F9E9C.v;
            D_003F9E9C.v = f;
            STORE_A(p - 4, q - 4);
            p += 2;
            q += 2;
            LOAD_A(p - 4, q - 4);
            CALLMS(0x0);
            f = !f;
            D_003F9E9C.v = f;
            STORE_B(p - 4, q - 4);
            finish(p - 2, q - 2, u.t, f);
        } else {
            s32 f;

            LOAD_B(p - 4, q - 4);
            CALLMS(0x190);
            f = !D_003F9E9C.v;
            D_003F9E9C.v = f;
            STORE_A(p - 4, q - 4);
            finish(p - 2, q - 2, u.t, f);
        }

        p = g->vtx + (i * g->cols + 1);
        q = g->vtx + ((i + 2) * g->cols + 1);
        D_003F9E9C.v = 0;
        LOAD_FIRST(p, q);
        p += 2;
        q += 2;
        LOAD_A(p, q);
        p += 2;
        q += 2;
        run(0);
        for (n = 5; n < g->cols; n += 2) {
            s32 sel = D_003F9E9C.v;

            load(p, q, sel);
            run(sel);
            store(p - 4, q - 4);
            p += 2;
            q += 2;
        }
        {
            s32 sel = D_003F9E9C.v;

            load(p - 4, q - 4, sel);
            run(sel);
            store(p - 4, q - 4);
        }
        finish2(p - 2, q - 2, u.t);
    }
}
