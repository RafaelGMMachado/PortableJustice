#include "../include/function_names.h"
struct Obj {
    char pad[0xBC];
    int bc;
    char *name;
};
struct Node {
    struct Obj *obj;
    int id;
    int pad8;
    struct Node *next;
};
struct L {
    char pad[0x88];
    struct Node *list;
};
extern int lib_strcasecmp(const char *a, const char *b);

int FUN_00331b40(struct L *l, const char *name, int id)
{
    struct Node *n;

    for (n = l->list; n; n = n->next) {
        char *s = n->obj->name;

        if (id) {
            if (s && !lib_strcasecmp(s, name) && id == n->id) {
                return n->obj->bc;
            }
        } else {
            if (s && !lib_strcasecmp(s, name)) {
                return n->obj->bc;
            }
        }
    }
    return 0;
}
