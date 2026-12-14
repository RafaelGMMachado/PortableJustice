/* Chamada virtual nos itens da lista cujo tipo não é 1. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEntry { s16 delta; s16 index; void (*fn)(void *, s32); };
struct VTable { u8 pad[0xD8]; struct VEntry e; };
struct Item { s32 type; u8 pad[0x28]; struct VTable *vtbl; };
struct Node { struct Item *item; struct Node *next; };
struct List { struct Node *head; };

static inline s32 other(struct Item *it) { return it->type != 1; }

void FUN_003283a8(struct List *self)
{
    struct Node *n;

    for (n = self->head; n; n = n->next) {
        struct Item *it = n->item;
        if (other(it)) {
            struct VEntry *e = &it->vtbl->e;
            e->fn((u8 *)it + e->delta, 0);
        }
    }
}
