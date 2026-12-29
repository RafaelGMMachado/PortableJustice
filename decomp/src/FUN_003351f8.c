#include "../include/common.h"

typedef struct Node { void *obj; u8 pad04[8]; struct Node *next; } Node;
typedef struct { u8 pad00[0x70]; s64 time; u8 pad78[0x10]; Node *head; } List;

extern void FUN_00335238(void *);

void FUN_003351f8(List *self)
{
    Node *n;

    self->time = 0;
    for (n = self->head; n != 0; n = n->next)
        FUN_00335238(n->obj);
}
