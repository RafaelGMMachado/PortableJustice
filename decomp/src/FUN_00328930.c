#include "../include/function_names.h"
struct Obj;
struct VEnt {
    short delta;
    short index;
    char *(*fn)(void *self);
};
struct Obj {
    int type;
    char pad[0x2C - 4];
    struct VEnt *vtbl;
};
struct Node {
    struct Obj *obj;
    char pad[0x1C];
    struct Node *next;
};
struct L {
    struct Node *head;
};
extern int lib_strcasecmp(const char *a, const char *b);

static inline char *get_name(struct Obj *o)
{
    return o->vtbl[21].fn((char *)o + o->vtbl[21].delta);
}

struct Obj *FUN_00328930(struct L *l, const char *name)
{
    struct Node *n;

    for (n = l->head; n; n = n->next) {
        struct Obj *o = n->obj;

        if (o && o->type == 3 && get_name(o) && name && !lib_strcasecmp(name, get_name(o))) {
            return o;
        }
    }
    return 0;
}
