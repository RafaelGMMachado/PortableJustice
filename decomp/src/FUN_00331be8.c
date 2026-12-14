/* Destroi os objetos da lista em +0x88 e libera os nos. Nomes sao hipoteses. */
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct { s16 delta; s16 pad; void (*fn)(void *self, s32 flags); } FUN_00331be8_Slot;
typedef struct { u8 pad00[0x2C]; FUN_00331be8_Slot *vtbl; } FUN_00331be8_Item;
typedef struct { u8 pad00[0xBC]; FUN_00331be8_Item *item; } FUN_00331be8_Obj;
typedef struct FUN_00331be8_Node { FUN_00331be8_Obj *obj; s32 pad04[2]; struct FUN_00331be8_Node *next; } FUN_00331be8_Node;
typedef struct { u8 pad00[0x88]; FUN_00331be8_Node *head; } FUN_00331be8_Self;

asm(".extern D_003FA21C, 4");
extern s32 D_003FA21C;
extern void FUN_0017c7e8(void *p);

void FUN_00331be8(FUN_00331be8_Self *self)
{
    FUN_00331be8_Node *node;
    FUN_00331be8_Node *next;
    FUN_00331be8_Item *item;

    if (self->head != 0) {
        next = self->head;
        do {
            node = next;
            next = next->next;
            item = node->obj->item;
            if (item != 0) {
                FUN_00331be8_Slot *s = &item->vtbl[1];
                s->fn((u8 *)item + s->delta, 3);
                D_003FA21C--;
            }
            FUN_0017c7e8(node);
        } while (next != 0);
        self->head = 0;
    }
}
