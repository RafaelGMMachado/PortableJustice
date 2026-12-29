struct Obj { int u0; int u4; int u8; int fC; };
struct Node { struct Obj *obj; char pad[0x40]; int id; struct Node *next; };
struct List { struct Node *head; };

int FUN_0032eea8(struct List *l, int id)
{
    struct Node *n;

    for (n = l->head; n != 0; n = n->next) {
        if (n->id == id) {
            return n->obj->fC;
        }
    }
    return 0;
}
