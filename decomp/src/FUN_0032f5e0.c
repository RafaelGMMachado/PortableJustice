/* FUN_0032f5e0: zera o estado do quadro e, a partir do último nó da lista, monta e envia cada item. */
#include "../include/function_names.h"
typedef signed char s8;
typedef short s16;
typedef int s32;

asm(".extern D_003FA818, 4");
extern s8 D_003FA818;
extern s16 D_003FA0F8;
extern s32 D_003FA110;
extern s32 D_003FA114;

typedef struct {
    char pad0[8];
    void *handle; /* 0x08 */
} Model;

typedef struct Node {
    Model *model; /* 0x00 */
    char pad4[0x44];
    struct Node *prev; /* 0x48 */
    struct Node *next; /* 0x4C */
} Node;

typedef struct {
    char pad[32];
} BlockA;

typedef struct {
    char pad[48];
} BlockB;

extern void FUN_00329640(BlockA *a);
extern void FUN_00327c50(BlockB *b);
extern void FUN_0032a618(void *handle, BlockA *a, BlockB *b);
extern void FUN_00332ab8(void *handle);
extern void FUN_001a6b40(void);
extern void character_select_draw(void);

void FUN_0032f5e0(Node **list) {
    Node *node;
    Node *first;

    D_003FA0F8 = 0;
    D_003FA110 = 0;
    D_003FA114 = 0;

    first = 0;
    for (node = *list; node; node = node->prev) {
        first = node;
    }
    for (node = first; node; node = node->next) {
        BlockA a;
        BlockB b;

        FUN_00329640(&a);
        FUN_00327c50(&b);
        FUN_0032a618(node->model->handle, &a, &b);
        FUN_00332ab8(node->model->handle);
    }
    if (D_003FA818 == 3) {
        FUN_001a6b40();
    } else if (D_003FA818 == 1) {
        character_select_draw();
    }
}
