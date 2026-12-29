/* FUN_00305d40: construtor com oito sub-objetos com handle e uma lista de ponteiros para eles. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    void *p;
} Handle;

typedef struct {
    s32 a;                  /* 0x00 */
    Handle h;               /* 0x04 */
    void *vtbl;             /* 0x08 */
    s32 kind;               /* 0x0C */
} Node;

typedef struct {
    Node n;                 /* 0x00 */
    s32 x;                  /* 0x10 */
    s32 y;                  /* 0x14 */
    s32 f18;                /* 0x18 */
    s32 z;                  /* 0x1C */
    char pad20[8];
} NodeA;                    /* 0x28 */

typedef struct {
    Node n;
    char pad10[4];
} NodeB;                    /* 0x14 */

typedef struct {
    Node n;
    char pad10[4];
    s32 extra;              /* 0x14 */
} NodeC;                    /* 0x18 */

typedef struct {
    char pad0[4];
    void *vtbl;             /* 0x004 */
    NodeA a[5];             /* 0x008 */
    NodeB d0;               /* 0x0D0 */
    NodeB e4;               /* 0x0E4 */
    NodeC f8;               /* 0x0F8 */
    Node *list[8];          /* 0x110 */
} Obj;

extern void GuardianState_construct(Obj *self);
extern void handle_set(Handle *h, void *p);
extern char D_003C5AC0[];
extern char D_003C5B00[];
extern char D_003C5B30[];
extern char D_003C5B60[];
extern char D_003C5B90[];
extern char D_003C5BC0[];

static inline void handle_init(Handle *h, void *p) {
    h->p = 0;
    handle_set(h, p);
}

static inline void node_init(Node *n) {
    n->vtbl = D_003C5BC0;
    n->a = 0;
    handle_init(&n->h, 0);
}

static inline void nodeA_init(NodeA *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5B90;
    n->x = 0;
    n->y = 0;
    n->z = 0;
}

static inline void nodeB_init(NodeB *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5B60;
}

static inline void nodeE_init(NodeB *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5B30;
}

static inline void nodeC_init(NodeC *n) {
    node_init(&n->n);
    n->extra = 0;
    n->n.vtbl = D_003C5B00;
}

Obj *GuardianAttackState_construct(Obj *self) {
    GuardianState_construct(self);
    self->vtbl = D_003C5AC0;
    nodeA_init(&self->a[0]);
    nodeA_init(&self->a[1]);
    nodeA_init(&self->a[2]);
    nodeA_init(&self->a[3]);
    nodeA_init(&self->a[4]);
    nodeB_init(&self->d0);
    nodeE_init(&self->e4);
    nodeC_init(&self->f8);
    self->list[0] = &self->a[0].n;
    self->list[1] = &self->a[1].n;
    self->list[2] = &self->a[2].n;
    self->list[3] = &self->a[3].n;
    self->list[4] = &self->a[4].n;
    self->a[1].n.kind = 1;
    self->a[2].n.kind = 2;
    self->a[3].n.kind = 3;
    self->a[0].n.kind = 0;
    self->a[4].n.kind = 4;
    self->list[6] = &self->e4.n;
    self->list[5] = &self->d0.n;
    self->list[7] = &self->f8.n;
    return self;
}
