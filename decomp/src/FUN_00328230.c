/* Destrói uma lista de objetos virtuais (destrutor). Nomes são hipóteses. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct FUN_00328230_VEntry {
    s16 delta;
    s16 index;
    void (*fn)();
};

struct FUN_00328230_VTable {
    u8 pad00[8];
    struct FUN_00328230_VEntry destroy; /* 0x08 */
};

struct FUN_00328230_Obj {
    u8 pad00[0x2C];
    struct FUN_00328230_VTable *vtbl;  /* 0x2C */
};

struct FUN_00328230_Node {
    struct FUN_00328230_Obj *obj;
    struct FUN_00328230_Node *next;
};

struct FUN_00328230_List {
    struct FUN_00328230_Node *head;
    s32 count;
};

extern void FUN_0017c7e8(void *ptr);

void FUN_00328230(struct FUN_00328230_List *self, s32 flags)
{
    struct FUN_00328230_Node *node;
    struct FUN_00328230_Node *next;

    next = self->head;
    if (next != 0) {
        /* braços iguais de propósito: sem isso `node->next` é lido pelo registrador errado */
        if (next->obj != 0)
            node = next;
        else
            node = next;
        do {
            next = node->next;
            if (node->obj != 0)
                node->obj->vtbl->destroy.fn((u8 *)node->obj + node->obj->vtbl->destroy.delta, 3);
            FUN_0017c7e8(node);
            node = next;
        } while (next != 0);
    }
    self->head = 0;
    self->count = 0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
