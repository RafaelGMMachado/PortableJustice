/* FUN_0017cc90: esvazia a lista, destruindo cada no por chamada virtual, e zera os campos. */
struct N { struct N *next; };
struct E { short delta; short index; void (*fn)(void *, struct N *); };
struct O { struct N *head; int f4; char pad[0x10]; int f18; int f1c; int f20; char pad2[0x20]; struct E *vt; };
extern void FUN_0017cff8(struct O *);
static inline void del(struct O *o, struct N *n) { struct E *e = &o->vt[3]; e->fn((char *)o + e->delta, n); }
static inline void clear(struct O *o) {
    struct N *n, *x;
    n = o->head; if (n) do { x = n->next; del(o, n); n = x; } while (n);
}
void FUN_0017cc90(struct O *o)
{
    FUN_0017cff8(o);
    clear(o);
    o->head = 0;
    o->f4 = 0;
    o->f18 = 0;
    o->f1c = 0;
    o->f20 = 0;
}
