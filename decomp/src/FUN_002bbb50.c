#include "../include/function_names.h"
struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, void *, int);
};
struct Obj { struct VEntry *vt; };
struct Z { char pad[0xC]; int fC; };
struct Q { char pad[4]; struct Z *f4; char pad2[8]; unsigned flags; };
extern void *handle_target(void *);
#define CALL(c) self->vt[5].fn((char *)self + self->vt[5].delta, r, c)

void StandardAction_v3(struct Obj *self, struct Q *q)
{
    void *r = handle_target(q);
    unsigned f = q->flags;
    if (f & 0x7C000000) {
        int has = 0;
        if (q->f4)
            has = q->f4->fC != 0;
        if (has) {
            if (f & 0x20000000)
                CALL(0x10);
            else if (f & 0x10000000)
                CALL(0xF);
            else if (f & 0x08000000)
                CALL(0xE);
            else if (f & 0x04000000)
                CALL(0xD);
        } else if (f & 0x04000000) {
            CALL(0xD);
        }
    }
}
