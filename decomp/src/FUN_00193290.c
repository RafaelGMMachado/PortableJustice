#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Node {
    s32 total;            /* 0x00 */
    s32 cost;             /* 0x04 */
    s32 h;                /* 0x08 */
    u16 x;                /* 0x0C */
    u16 y;                /* 0x0E */
    s32 key;              /* 0x10 */
    s32 n;                /* 0x14 */
    struct Node *parent;  /* 0x18 */
    s32 f1C;
    struct Node *adj[8];  /* 0x20 */
} Node;

typedef struct Cell {
    char p0[0xC];
    u16 x;                /* 0x0C */
    u16 y;                /* 0x0E */
    s32 key;              /* 0x10 */
} Cell;

typedef struct Queue {
    char p0[0x10];
    s32 f10;              /* 0x10 */
    s32 f14;              /* 0x14 */
    char p18[8];
    s32 full;             /* 0x20 */
    Node *open;           /* 0x24 */
    Node *closed;         /* 0x28 */
    char p2C[4];
    Node *best;           /* 0x30 */
} Queue;

extern char D_00667880[];
extern s32 FUN_001928f0(Node *, Cell *, s32);
extern Node *FUN_00193498(Queue *, Node *, s32);
extern void FUN_00193570(Queue *, Node *);
extern Node *FUN_0017cbf8(void *);
extern s32 FUN_00192ab8(Queue *, s32, s32, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_001934c8(Queue *, Node *);
extern s32 FUN_00193538(Queue *);

static inline void add_adj(Node *node, Node *c)
{
    node->adj[node->n++] = c;
}

/* Expande um vizinho na busca de caminho: reaproveita no aberto/fechado ou cria (nomes sao hipoteses). */
s32 FUN_00193290(Queue *q, Node *node, Cell *cell, s32 dir)
{
    s32 g = node->cost + FUN_001928f0(node, cell, dir);
    Node *c;
    Node *nn;

    c = FUN_00193498(q, q->open, cell->key);
    if (c != 0) {
        add_adj(node, c);
        if (g < c->cost) {
            __asm__(""); /* sem codigo: alonga a vida de node e da s1 a q */
            c->total = g + c->h;
            c->cost = g;
            c->parent = node;
        }
        return 1;
    }
    c = FUN_00193498(q, q->closed, cell->key);
    if (c != 0) {
        add_adj(node, c);
        if (g < c->cost) {
            c->parent = node;
            c->cost = g;
            c->total = g + c->h;
            FUN_00193570(q, c);
        }
        return 1;
    }
    nn = FUN_0017cbf8(D_00667880);
    if (nn == 0) {
        return 0;
    }
    nn->x = cell->x;
    nn->y = cell->y;
    nn->n = 0;
    nn->parent = node;
    nn->key = cell->key;
    nn->cost = g;
    nn->h = FUN_00192ab8(q, q->f10, nn->key, q->f14);
    nn->total = nn->cost + nn->h;
    lib_memset(nn->adj, 0, 0x20);
    nn->f1C = 0;
    if (nn->h < q->best->h || (nn->h == q->best->h && nn->cost < q->best->cost)) {
        q->best = nn;
    }
    FUN_001934c8(q, nn);
    add_adj(node, nn);
    if (FUN_00193538(q) >= 0x10) {
        q->full = 1;
    }
    return 1;
}
