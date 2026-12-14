/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
asm(".extern D_003FB9C0, 4");
asm(".extern D_003FB9C8, 4");
asm(".extern D_003FB9D0, 4");
asm(".extern D_003FB9D8, 4");
asm(".extern D_003FB9E0, 4");
asm(".extern D_003FB9E8, 4");
asm(".extern D_003FB9F0, 4");
asm(".extern D_003FB9F8, 4");
asm(".extern D_003FBA00, 4");
asm(".extern D_003FBA08, 4");
asm(".extern D_003FBA10, 4");
asm(".extern D_003FBA18, 4");
asm(".extern D_003FBA20, 4");
asm(".extern D_003FBA28, 4");
asm(".extern D_003FBA30, 4");
asm(".extern D_003FBA38, 4");
asm(".extern D_003FBA40, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* construção e destruição de vetor, como o g++ 2.95 gera */
#define CTORS(T, arr, n, f) { T *p = arr; int i; for (i = (n) - 1; i != -1; i--) { f(p); p++; } }
#define DTORS(T, arr, n, call) if (arr) { T *p = (T *)(arr) + (n); while (p != (T *)(arr)) { p--; call; } }

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
struct P { int a; int b; };
typedef struct Base { int a, b; void *vt; } Base;
typedef struct L1 { Base b; s16 c, e; u8 f; } L1;
typedef struct L2 { Base b; s32 c; u8 p[2]; s16 e; } L2;
extern int D_003FB9C0;
extern struct P D_003FB9C8, D_003FB9D0, D_003FB9D8, D_003FB9E0, D_003FB9E8, D_003FB9F0, D_003FB9F8, D_003FBA00, D_003FBA08, D_003FBA10, D_003FBA18, D_003FBA20, D_003FBA28, D_003FBA30;
extern int *D_003FBA38;
extern int D_003FBA40;
extern L1 D_006C79C8;
extern L2 D_006C79E0;
extern V3 D_006C79F8;
extern char D_003B57F0[], D_003B57D8[];
extern void FUN_002783b0(struct P *);
extern void FUN_00278558(struct P *);
extern void FUN_002784a0(struct P *);
extern void FUN_00278cc8(struct P *);
extern void FUN_00278c08(struct P *);
extern void FUN_00278dd8(struct P *);
extern void FUN_00278ed0(struct P *);
extern void FUN_00278b00(struct P *);
extern void FUN_00278a38(struct P *);
extern void FUN_00278948(struct P *);
extern void FUN_00278620(struct P *);
extern void FUN_00278848(struct P *);
extern void FUN_00278300(struct P *);
extern void FUN_00278700(struct P *);
extern void FUN_002783e8(struct P *, int);
extern void FUN_00278590(struct P *, int);
extern void FUN_002784d8(struct P *, int);
extern void FUN_00278d00(struct P *, int);
extern void FUN_00278c40(struct P *, int);
extern void FUN_00278e10(struct P *, int);
extern void FUN_00278f08(struct P *, int);
extern void FUN_00278b38(struct P *, int);
extern void FUN_00278a70(struct P *, int);
extern void FUN_00278980(struct P *, int);
extern void FUN_00278658(struct P *, int);
extern void FUN_00278880(struct P *, int);
extern void FUN_00278338(struct P *, int);
extern void FUN_00278738(struct P *, int);
extern Base *FUN_0019d000(Base *);
extern void FUN_0019d090(Base *, int);
extern void FUN_0025a200(int **, int);
extern void FUN_00174b78(int **);

static inline void l1_ctor(L1 *p) { FUN_0019d000(&p->b); p->b.vt = D_003B57F0; p->c = 0; p->e = 0; p->f = 0; }
static inline void l2_ctor(L2 *p) { FUN_0019d000(&p->b); p->b.vt = D_003B57D8; p->c = 0; p->e = 0; }
static inline void l1_dtor(L1 *p) { p->b.vt = D_003B57F0; FUN_0019d090(&p->b, 2); }
static inline void l2_dtor(L2 *p) { p->b.vt = D_003B57D8; FUN_0019d090(&p->b, 2); }

void FUN_002790b0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB9C0);
            FUN_002783b0(&D_003FB9C8);
            FUN_00278558(&D_003FB9D0);
            FUN_002784a0(&D_003FB9D8);
            FUN_00278cc8(&D_003FB9E0);
            FUN_00278c08(&D_003FB9E8);
            FUN_00278dd8(&D_003FB9F0);
            FUN_00278ed0(&D_003FB9F8);
            FUN_00278b00(&D_003FBA00);
            FUN_00278a38(&D_003FBA08);
            FUN_00278948(&D_003FBA10);
            FUN_00278620(&D_003FBA18);
            FUN_00278848(&D_003FBA20);
            FUN_00278300(&D_003FBA28);
            FUN_00278700(&D_003FBA30);
            l1_ctor(&D_006C79C8);
            D_003FBA38 = 0;
            FUN_0025a200(&D_003FBA38, 0);
            l2_ctor(&D_006C79E0);
            D_003FBA40 = 0;
            v3_set(&D_006C79F8, 0.0f, 0.0f, 0.0f);
        } else {
            l2_dtor(&D_006C79E0);
            FUN_00174b78(&D_003FBA38);
            l1_dtor(&D_006C79C8);
            FUN_00278738(&D_003FBA30, 2);
            FUN_00278338(&D_003FBA28, 2);
            FUN_00278880(&D_003FBA20, 2);
            FUN_00278658(&D_003FBA18, 2);
            FUN_00278980(&D_003FBA10, 2);
            FUN_00278a70(&D_003FBA08, 2);
            FUN_00278b38(&D_003FBA00, 2);
            FUN_00278f08(&D_003FB9F8, 2);
            FUN_00278e10(&D_003FB9F0, 2);
            FUN_00278c40(&D_003FB9E8, 2);
            FUN_00278d00(&D_003FB9E0, 2);
            FUN_002784d8(&D_003FB9D8, 2);
            FUN_00278590(&D_003FB9D0, 2);
            FUN_002783e8(&D_003FB9C8, 2);
            FUN_0017c738(&D_003FB9C0, 2);
        }
    }
}
