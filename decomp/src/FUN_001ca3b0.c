/* FUN_001ca3b0 (StickyLoogieEffect): ultimo objeto da lista cujo tipo passa em FUN_00345ba8. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct Class Class;
typedef struct VTable { void *typeinfo; Class *(*getClass)(void); } VTable;
typedef struct Obj { char pad0[0x2C]; VTable *vt; } Obj;
typedef struct Node { struct Node *next; char pad4[8]; Obj *obj; } Node;
typedef struct Owner { char pad0[0x824]; Node *head; } Owner;

extern s32 lib_type_info_equal(Class *c, Class *base);

Obj *FUN_001ca3b0(Owner *self, Class *base) {
    Obj *found = 0;
    Node *n;

    for (n = self->head; n != 0; n = n->next) {
        if (n->obj != 0 && lib_type_info_equal(n->obj->vt->getClass(), base)) {
            found = n->obj;
        }
    }
    return found;
}
