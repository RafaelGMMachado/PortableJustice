#include "../include/function_names.h"
struct Obj;
struct VEnt {
    short delta;
    short index;
    char *(*fn)(void *self);
};
struct Obj {
    char pad[4];
    unsigned short id;
    char pad2[0x2C - 6];
    struct VEnt *vtbl;
};
struct Node {
    struct Obj *obj;
    struct Node *next;
};
struct L {
    char pad[0xC4];
    struct Node *list;
};
extern int lib_strcasecmp(const char *a, const char *b);

struct Obj *FUN_00331da0(struct L *l, const char *name, int id)
{
    struct Node *n;

    if (name) {
        if (!*name) {
            return 0;
        }
    for (n = l->list; n; n = n->next) {
        struct VEnt *e = &n->obj->vtbl[20];
        char *s = e->fn((char *)n->obj + e->delta);

        if (s && !lib_strcasecmp(s, name)) {
            if (!id) {
                return n->obj;
            }
            if (n->obj->id == id) {
                return n->obj;
            }
        }
    }
    }
    return 0;
}
