extern void FUN_0030f198(void *);
struct C { char pad[0x58]; char f; };
struct S { struct C *c; int pad; int a; int pad1; int d; };
void FUN_0030f148(struct S *o, int v) {
    if (o->a != v) {
        o->a = v;
        if (o->c->f == 2) {
            FUN_0030f198(o);
            o->d = 0;
        }
    }
}
