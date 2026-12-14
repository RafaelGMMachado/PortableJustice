/* Destrói todos os itens da lista do objeto. Nomes são hipóteses. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct FUN_003317c8_VEntry {
    s16 delta;
    s16 index;
    void (*fn)();
};

struct FUN_003317c8_VTable {
    u8 pad00[8];
    struct FUN_003317c8_VEntry destroy;  /* 0x08 */
    u8 pad10[0xE8];
    struct FUN_003317c8_VEntry release;  /* 0xF8 */
};

struct FUN_003317c8_Obj {
    u8 pad00[0x2C];
    struct FUN_003317c8_VTable *vtbl;    /* 0x2C */
};

struct FUN_003317c8_Node {
    struct FUN_003317c8_Obj *obj;
    struct FUN_003317c8_Node *next;
};

struct FUN_003317c8_Self {
    u8 pad00[0xC4];
    struct FUN_003317c8_Node *head;      /* 0xC4 */
};

asm(".extern D_003FA220, 4");
extern s32 D_003FA220;
extern void FUN_0017c7e8(void *ptr);

void FUN_003317c8(struct FUN_003317c8_Self *self)
{
    struct FUN_003317c8_Node *node, *next;
    struct FUN_003317c8_Obj *obj;

    if (self->head == 0) return;
    next = self->head;
    do {
 node = next;
 next = next->next;
 node->obj->vtbl->release.fn((u8 *)node->obj + node->obj->vtbl->release.delta);
 if (node->obj != 0) node->obj->vtbl->destroy.fn((u8 *)node->obj + node->obj->vtbl->destroy.delta, 3);
 D_003FA220--;
 FUN_0017c7e8(node);
 } while (next != 0);
    self->head = 0;
}
