/* Chamada virtual em todos os itens da lista. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VTable { u8 pad[0xF8]; struct VEntry e; };
struct Item { u8 pad[0x2C]; struct VTable *vtbl; };
struct Node { struct Item *item; struct Node *next; };
struct List { struct Node *head; };

void FUN_00328470(struct List *self)
{
    struct Node *n;

    for (n = self->head; n; n = n->next) {
        struct Item *it = n->item;
        struct VEntry *e = &it->vtbl->e;
        e->fn((u8 *)it + e->delta);
    }
}
