/* Devolve os nós da lista ao pool e encerra o pool. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Node { u8 pad[0x20]; struct Node *next; } Node;
typedef struct { Node *head; u8 pool[4]; } Self;

extern void FUN_0017cc70(void *pool, void *node);
extern void FUN_0017ce48(void *pool);

void FUN_003285b0(Self *self)
{
    Node *node;
    Node *next;

    if (self->head != 0) {
        next = self->head;
        do {
            node = next;
            next = next->next;
            FUN_0017cc70(self->pool, node);
        } while (next != 0);
        self->head = 0;
    }
    FUN_0017ce48(self->pool);
}
