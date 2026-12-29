struct Obj;
struct VEnt {
    short delta;
    short index;
    void *(*fn)();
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

static inline void *is_group(struct Obj *o)
{
    return o->vtbl[22].fn((char *)o + o->vtbl[22].delta);
}

static inline struct Obj *find_child(struct Obj *o, const char *name)
{
    return o->vtbl[23].fn((char *)o + o->vtbl[23].delta, name);
}

struct Obj *FUN_003289e8(struct L *l, const char *name)
{
    struct Node *n;
    struct Obj *r;

    if (!l->head) {
        return 0;
    }
    r = 0;
    for (n = l->head; n; n = n->next) {
        if (n->obj && is_group(n->obj)) {
            r = find_child(n->obj, name);
            if (r && r->vtbl) {
                return r;
            }
        }
    }
    return r;
}
