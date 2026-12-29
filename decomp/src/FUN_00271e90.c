/* FUN_00271e90: desenha o ator (modelo com duas pontas presas em ossos) e os 3 emissores dele.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Emit { char p[0x30]; } Emit;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0x138];
    Mat mat;            /* 0x13C */
    char p16C[0xBC];
    Emit e0;            /* 0x228 */
    Emit e1;            /* 0x258 */
    Emit e2;            /* 0x288 */
    char p2B8[0xC];
    V3 a;               /* 0x2C4 */
    V3 b;               /* 0x2D0 */
} Self;

/* O mesmo slot da pilha serve de posicao (ossos) e de cor (emissores). */
typedef union Tmp { V3 p; C4 c; } Tmp;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef V3 *(*PFPos)(void *);
typedef f32 (*PFf)(void *);

#define VCALL(T, o, n) (((T)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d))

extern void BreakableCar_v24(Self *);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern u32 StandardModel_v10(void *);
extern void *StandardModel_v2(void *);
extern void *StandardModel_v4(void *);
extern u64 StandardModel_v6(void *);
extern void FUN_00172608(C4 *);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3 *, Mat *, void *, u64, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, V3 *, Mat *, void *, int, s32, s32);
#endif
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);

#ifdef __mips__
#define MOVE(d, o) __asm__("move %0,%1" : "=&r"(d) : "r"(o))
#else
#define MOVE(d, o) ((d) = (o))
#endif
static inline void c4set(C4 *c, s32 r, s32 g, s32 b, s32 a) { c->r = r; c->g = g; c->b = b; c->a = a; }
static inline void c4set2(C4 *c, s32 r, s32 g, s32 b, s32 a) { c->a = a; c->r = r; c->b = b; c->g = g; }
static inline void cor(C4 *c, u32 v) { c4set(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF, 0); }
#define PC (&u.c)
#define PC2 (&u.c)

static inline void mcopia(Mat *d, Mat *s) { *d = *s; }
/* O original recalcula o endereco de m em cada chamada; depende do quadro. */
#ifdef __mips__
register char *sp_reg asm("$29");
#define PMAT ((Mat *)(sp_reg + 16))
#else
#define PMAT (&m)
#endif
void PoliceCar_v24(Self *self)
{
    BreakableCar_v24(self);
    {
        Obj *o = (Obj *)VCALL(PFP, (Obj *)self, 39);

        if (VCALL(PFI, o, 8))
            return;
    }
    {
    Mat m;
    u32 col;
    Tmp u, w;
    V3 p3;
    V3 *pu;
    m = self->mat;
    { Obj *o = (Obj *)VCALL(PFP, (Obj *)self, 39); void *h = VCALL(PFP, o, 2); s32 id; u.p = *VCALL(PFPos, (Obj *)self, 1); pu = &u.p; id = VCALL(PFI, (Obj *)self, 3); FUN_0017e2c0(h, pu, id, 0, 5, &self->a, 0, VCALL(PFf, (Obj *)self, 15)); }
    { Obj *o = (Obj *)VCALL(PFP, (Obj *)self, 39); void *h = VCALL(PFP, o, 2); s32 id; *(pu = &u.p) = *VCALL(PFPos, (Obj *)self, 1); id = VCALL(PFI, (Obj *)self, 3); FUN_0017e2c0(h, (V3 *)&u, id, 0, 4, &self->b, 0, VCALL(PFf, (Obj *)self, 15)); }
    col = StandardModel_v10(&self->e0); cor(&w.c, col);
    *(C4 *)pu = w.c;
    FUN_00172608(PC);
    { void *md = StandardModel_v2(&self->e0); void *tx = StandardModel_v4(&self->e0); u64 z; V3 *q; { V3 *z_ = VCALL(PFPos, (Obj *)self, 1); q = &p3; *q = *z_; } z = StandardModel_v6(&self->e0); gs_send_registers(md, tx, 0, q, PMAT, 0, z, 0, 0); }
    col = StandardModel_v10(&self->e1); cor(&u.c, col);
    FUN_00172608(PC);
    { void *md = StandardModel_v2(&self->e1); void *tx = StandardModel_v4(&self->e1); u64 z; V3 *q = &w.p; *q = *VCALL(PFPos, (Obj *)self, 1); z = StandardModel_v6(&self->e1); gs_send_registers(md, tx, 0, q, PMAT, 0, z, 0, 0); }
    col = StandardModel_v10(&self->e2); cor(&u.c, col);
    FUN_00172608(PC);
    { void *md = StandardModel_v2(&self->e2); void *tx = StandardModel_v4(&self->e2); u64 z; V3 *q = &w.p; *q = *VCALL(PFPos, (Obj *)self, 1); z = StandardModel_v6(&self->e2); gs_send_registers(md, tx, 0, q, PMAT, 0, z, 0, 0); }
    FUN_0017ea50();
    FUN_00172898();
    }
}
