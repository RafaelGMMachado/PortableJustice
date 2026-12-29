/* Inicializador estatico do g++: __static_initialization_and_destruction_0 (feito a mao). */
#include "../include/function_names.h"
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
extern void DummyExternalForce_construct(struct P *);
extern void DummyMaster_construct(struct P *);
extern void DummySlave_construct(struct P *);
extern void DummyModel_construct(struct P *);
extern void DummyScripting_construct(struct P *);
extern void DummyCreature_construct(struct P *);
extern void DummyEffects_construct(struct P *);
extern void DummyBehavior_construct(struct P *);
extern void DummyBehaviorThread_construct(struct P *);
extern void DummyAction_construct(struct P *);
extern void DummyAnimation_construct(struct P *);
extern void DummyTarget_construct(struct P *);
extern void DummySteering_construct(struct P *);
extern void DummyActivityMetrics_construct(struct P *);
extern void DummyExternalForce_destroy(struct P *, int);
extern void DummyMaster_destroy(struct P *, int);
extern void DummySlave_destroy(struct P *, int);
extern void DummyModel_destroy(struct P *, int);
extern void DummyScripting_destroy(struct P *, int);
extern void DummyCreature_destroy(struct P *, int);
extern void DummyEffects_destroy(struct P *, int);
extern void DummyBehavior_destroy(struct P *, int);
extern void DummyBehaviorThread_destroy(struct P *, int);
extern void DummyAction_destroy(struct P *, int);
extern void DummyAnimation_destroy(struct P *, int);
extern void DummyTarget_destroy(struct P *, int);
extern void DummySteering_destroy(struct P *, int);
extern void DummyActivityMetrics_destroy(struct P *, int);
extern Base *ScriptFunction_construct_0019d000(Base *);
extern void ScriptFunction_destroy(Base *, int);
extern void handle_set(int **, int);
extern void list_free_all(int **);

static inline void l1_ctor(L1 *p) { ScriptFunction_construct_0019d000(&p->b); p->b.vt = D_003B57F0; p->c = 0; p->e = 0; p->f = 0; }
static inline void l2_ctor(L2 *p) { ScriptFunction_construct_0019d000(&p->b); p->b.vt = D_003B57D8; p->c = 0; p->e = 0; }
static inline void l1_dtor(L1 *p) { p->b.vt = D_003B57F0; ScriptFunction_destroy(&p->b, 2); }
static inline void l2_dtor(L2 *p) { p->b.vt = D_003B57D8; ScriptFunction_destroy(&p->b, 2); }

void FUN_002790b0(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB9C0);
            DummyExternalForce_construct(&D_003FB9C8);
            DummyMaster_construct(&D_003FB9D0);
            DummySlave_construct(&D_003FB9D8);
            DummyModel_construct(&D_003FB9E0);
            DummyScripting_construct(&D_003FB9E8);
            DummyCreature_construct(&D_003FB9F0);
            DummyEffects_construct(&D_003FB9F8);
            DummyBehavior_construct(&D_003FBA00);
            DummyBehaviorThread_construct(&D_003FBA08);
            DummyAction_construct(&D_003FBA10);
            DummyAnimation_construct(&D_003FBA18);
            DummyTarget_construct(&D_003FBA20);
            DummySteering_construct(&D_003FBA28);
            DummyActivityMetrics_construct(&D_003FBA30);
            l1_ctor(&D_006C79C8);
            D_003FBA38 = 0;
            handle_set(&D_003FBA38, 0);
            l2_ctor(&D_006C79E0);
            D_003FBA40 = 0;
            v3_set(&D_006C79F8, 0.0f, 0.0f, 0.0f);
        } else {
            l2_dtor(&D_006C79E0);
            list_free_all(&D_003FBA38);
            l1_dtor(&D_006C79C8);
            DummyActivityMetrics_destroy(&D_003FBA30, 2);
            DummySteering_destroy(&D_003FBA28, 2);
            DummyTarget_destroy(&D_003FBA20, 2);
            DummyAnimation_destroy(&D_003FBA18, 2);
            DummyAction_destroy(&D_003FBA10, 2);
            DummyBehaviorThread_destroy(&D_003FBA08, 2);
            DummyBehavior_destroy(&D_003FBA00, 2);
            DummyEffects_destroy(&D_003FB9F8, 2);
            DummyCreature_destroy(&D_003FB9F0, 2);
            DummyScripting_destroy(&D_003FB9E8, 2);
            DummyModel_destroy(&D_003FB9E0, 2);
            DummySlave_destroy(&D_003FB9D8, 2);
            DummyMaster_destroy(&D_003FB9D0, 2);
            DummyExternalForce_destroy(&D_003FB9C8, 2);
            FUN_0017c738(&D_003FB9C0, 2);
        }
    }
}
