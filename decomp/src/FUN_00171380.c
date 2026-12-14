typedef struct Node { int key; void *obj; } Node;
typedef struct List { int a; unsigned n; } List;
extern Node *FUN_00386628(List *, unsigned);

void *FUN_00171380(List *l, int key)
{
    unsigned i;
    for (i = 0; i < l->n; i++) {
        if (FUN_00386628(l, i)->key == key) {
            return FUN_00386628(l, i)->obj;
        }
    }
    return 0;
}
