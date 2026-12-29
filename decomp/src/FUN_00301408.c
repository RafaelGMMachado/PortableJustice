/* FUN_00301408: construtor com cinco sub-objetos (classe base de no com handle, e derivadas). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *p;
} Handle;

typedef struct {
    s32 a;                  /* 0x00 */
    Handle h;               /* 0x04 */
    void *vtbl;             /* 0x08 */
    s32 x;                  /* 0x0C */
    s32 y;                  /* 0x10 */
} Node;

typedef struct {
    Node n;
    s32 extra;              /* 0x14 */
} NodeX;

typedef struct {
    s32 a;                  /* 0x00 */
    s32 b;                  /* 0x04 */
    char m[0x30];           /* 0x08 */
} Frame;

typedef struct {
    Node n;                 /* 0x00 (self+0x20) */
    Frame frame;            /* 0x14 */
    V3 v4C;                 /* 0x4C */
    V3 v58;                 /* 0x58 */
    s32 f64;                /* 0x64 */
} NodeF;

typedef struct {
    char pad0[4];
    void *vtbl;             /* 0x004 */
    NodeX n08;              /* 0x008 */
    NodeF n20;              /* 0x020 */
    char pad88[8];
    Node n90;               /* 0x090 */
    char padA4[0xC];
    Node nB0;               /* 0x0B0 */
    char padC4[4];
    NodeX nC8;              /* 0x0C8 */
    Node *list[5];          /* 0x0E0 */
    s32 fF4;                /* 0x0F4 */
    s32 fF8;                /* 0x0F8 */
} Obj;

extern void TheKeyState_construct(Obj *self);
extern void handle_set(Handle *h, void *p);
extern void *lib_memset(void *dst, s32 c, s32 n);
extern void FUN_00383760(Frame *f, V3 *pos, V3 *up);
extern char D_003C5750[];
extern char D_003C5790[];
extern char D_003C57C8[];
extern char D_003C5800[];
extern char D_003C5838[];
extern char D_003C5870[];
extern char D_003C58A8[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void handle_init(Handle *h, void *p) {
    h->p = 0;
    handle_set(h, p);
}

static inline void node_init(Node *n) {
    n->vtbl = D_003C58A8;
    n->a = 0;
    handle_init(&n->h, 0);
    n->x = 0;
    n->y = 0;
}

static inline void nodeA_init(NodeX *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5870;
    n->extra = 0;
}

static inline void nodeC_init(Node *n) {
    node_init(n);
    n->vtbl = D_003C5800;
}

static inline void nodeD_init(Node *n) {
    node_init(n);
    n->vtbl = D_003C57C8;
}

static inline void nodeE_init(NodeX *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5790;
    n->extra = 0;
}

static inline void frame_init(Frame *f) {
    V3 pos;
    V3 up;

    f->a = 0;
    f->b = 0;
    lib_memset(f->m, 0, 0x30);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(f, &pos, &up);
}

static inline void nodeB_init(NodeF *n) {
    node_init(&n->n);
    n->n.vtbl = D_003C5838;
    frame_init(&n->frame);
    v3_set(&n->v4C, 0.0f, 0.0f, 0.0f);
    v3_set(&n->v58, 0.0f, 0.0f, 0.0f);
    n->f64 = 0;
}

Obj *TheKeyStateAttack_construct(Obj *self) {
    TheKeyState_construct(self);
    self->vtbl = D_003C5750;
    nodeA_init(&self->n08);
    nodeB_init(&self->n20);
    nodeC_init(&self->n90);
    nodeD_init(&self->nB0);
    nodeE_init(&self->nC8);
    self->list[0] = &self->n08.n;
    self->list[1] = &self->n20.n;
    self->list[2] = &self->n90;
    self->list[3] = &self->nB0;
    self->list[4] = &self->nC8.n;
    self->fF4 = -1;
    self->fF8 = 0;
    return self;
}
