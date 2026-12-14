#include "../include/common.h"

struct FUN_00193538_Node { u8 pad00[0x18]; struct FUN_00193538_Node *next; };
struct FUN_00193538_List { u8 pad00[0x24]; struct FUN_00193538_Node *head; };

s32 FUN_00193538(struct FUN_00193538_List *list)
{
    struct FUN_00193538_Node *n = list->head;
    s32 c = 0;

    if (n) {
        c = 1;
        while ((n = n->next) != 0) {
            if (++c >= 0x11)
                break;
        }
    }
    return c;
}
