/* Libera o buffer em +0 e apaga a lista de objetos em +4. Nomes sao hipoteses. */
typedef unsigned char u8;

typedef struct FUN_003315a8_Node { u8 pad00[0x6C]; struct FUN_003315a8_Node *next; } FUN_003315a8_Node;
typedef struct { void *buf; FUN_003315a8_Node *head; } FUN_003315a8_Self;

extern void FUN_0017c808(void *p);
extern void FUN_00330f28(FUN_003315a8_Node *n);
extern void FUN_00330ee0(FUN_003315a8_Node *n, int flags);

void FUN_003315a8(FUN_003315a8_Self *self)
{
    FUN_003315a8_Node *node;
    FUN_003315a8_Node *next;

    if (self->buf != 0) {
        FUN_0017c808(self->buf);
        self->buf = 0;
    }
    if (self->head != 0) {
        next = self->head;
        do {
            node = next;
            next = next->next;
            FUN_00330f28(node);
            if (node != 0)
                FUN_00330ee0(node, 3);
        } while (next != 0);
        self->head = 0;
    }
}
