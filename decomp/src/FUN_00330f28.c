/* Apaga a lista de itens em +0x68 e libera o buffer em +0x64. Nomes sao hipoteses. */
typedef unsigned char u8;

typedef struct FUN_00330f28_Item { u8 pad00[0x2C]; struct FUN_00330f28_Item *next; } FUN_00330f28_Item;
typedef struct { u8 pad00[0x64]; void *buf; FUN_00330f28_Item *head; } FUN_00330f28_Self;

extern void FUN_00326988(FUN_00330f28_Item *item, int flags);
extern void FUN_0017c808(void *p);

void FUN_00330f28(FUN_00330f28_Self *self)
{
    FUN_00330f28_Item *item;
    FUN_00330f28_Item *next;

    if (self->head != 0) {
        next = self->head;
        do {
            item = next;
            next = next->next;
            if (item != 0)
                FUN_00326988(item, 3);
        } while (next != 0);
        self->head = 0;
    }
    if (self->buf != 0) {
        FUN_0017c808(self->buf);
        self->buf = 0;
    }
}
