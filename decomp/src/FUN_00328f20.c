struct Obj;
struct VEntry { short delta; short index; void (*fn)(void *); };
struct VTable { char pad[0xC8]; struct VEntry update; };
struct Obj { char pad[0x2C]; struct VTable *vt; };
struct Node { struct Obj *obj; char pad[0x1C]; struct Node *next; };
struct List { struct Node *head; char pad[0x48]; int active; };

void FUN_00328f20(struct List *l)
{
    struct Node *n;

    if (l == 0 || l->active == 0) {
        return;
    }
    for (n = l->head; n != 0; n = n->next) {
        if (n->obj != 0) {
            struct Obj *o = n->obj;

            o->vt->update.fn((char *)o + o->vt->update.delta);
        }
    }
}
