#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node33D8F8 {
    void *data;
    char pad4[0x24];
    struct Node33D8F8 *next;
} Node33D8F8;

typedef struct {
    char pad0[0x58];
    Node33D8F8 *head;
} Obj33D8F8;

extern void FUN_0033d2b8(Node33D8F8 *, s32);

void FText_v31(Obj33D8F8 *self) {
    Node33D8F8 *n = self->head;

    while (n != 0) {
        Node33D8F8 *cur = n;

        asm("" : "=r"(cur) : "0"(cur));
        n = cur->next;
        if (cur != 0) {
            FUN_0033d2b8(cur, 3);
        }
    }
    self->head = 0;
}
