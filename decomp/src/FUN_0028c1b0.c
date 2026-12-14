typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Node {
    void *a;
    void *b;
} Node;

typedef struct Sub {
    char pad0[0xC];
    float fC;
} Sub;

typedef struct Obj {
    char pad0[4];
    Sub *f4;
    unsigned int f8;
    char padC[4];
    char *vt;
    int f14;
    char pad18[4];
    Node node;
    char data[0x30];
} Obj;

extern char D_003BF068[];
extern void FUN_0027e0d8(Obj *);
extern void FUN_00374bec(void *, int, int);
extern void FUN_00383760(Node *, V3 *, V3 *);

static inline void NodeInit(Node *n)
{
    n->a = 0;
    n->b = 0;
}

static inline void V3Set(V3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *FUN_0028c1b0(Obj *self)
{
    V3 pos;
    V3 up;

    FUN_0027e0d8(self);
    self->vt = D_003BF068;
    self->f14 = 0;
    NodeInit(&self->node);
    FUN_00374bec(self->data, 0, 0x30);
    V3Set(&pos, 0.0f, 0.0f, 0.0f);
    V3Set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(&self->node, &pos, &up);
    self->f8 |= 0x14;
    self->f4->fC = 35.0f;
    return self;
}
