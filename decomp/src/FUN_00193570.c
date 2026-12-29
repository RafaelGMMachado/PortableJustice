typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Node {
    s32 total;            /* 0x00 */
    s32 cost;             /* 0x04 */
    s32 h;                /* 0x08 */
    char pC[8];
    s32 n;                /* 0x14 */
    struct Node *parent;  /* 0x18 */
    char p1C[4];
    struct Node *adj[1];  /* 0x20 */
} Node;

typedef struct Queue {
    char p0[0x34];
    s32 count;            /* 0x34 */
} Queue;

extern void FUN_001936b8(Queue *, Node *);
extern Node *FUN_00193738(Queue *);
extern s32 FUN_001928f0(Node *, Node *, s32);

void FUN_00193570(Queue *q, Node *node)
{
    s32 i;
    s32 n = node->n;
    s32 base = node->cost;
    Node *c;
    Node *cur;

    for (i = 0; i < n; i++) {
        s32 g = base + 1;

        c = node->adj[i];
        if (g < c->cost) {
            c->parent = node;
            c->cost = g;
            c->total = g + c->h;
            FUN_001936b8(q, c);
        }
    }
    while (q->count != 0) {
        cur = FUN_00193738(q);
        n = cur->n;
        for (i = 0; i < n; i++) {
            c = cur->adj[i];
            if (cur->cost + 1 < c->cost) {
                s32 g = cur->cost + FUN_001928f0(cur, c, -1);

                c->parent = cur;
                c->cost = g;
                c->total = g + c->h;
                FUN_001936b8(q, c);
            }
        }
    }
}
