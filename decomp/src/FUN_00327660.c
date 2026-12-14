#include "../include/common.h"
typedef struct Node { u8 pad00[0x28]; struct Node *prev; struct Node *next; } Node;
typedef struct { u8 pad[0x3C]; Node *head; } Obj;
void FUN_00327660(Obj *o, Node *n){ Node *p; n->next = 0; if (o->head == 0) { o->head = n; return; } p = o->head; while (p->next != 0) p = p->next; n->prev = p; p->next = n; }
