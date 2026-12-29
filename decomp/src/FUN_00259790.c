#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(void *); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct V3 { int x; int y; int z; } V3;
typedef struct M { int m[9]; V3 t; } M;
extern void FUN_0017e1f0(Obj *, Obj *, unsigned, V3 *, V3 *);
extern void *lib_memset(void *, int, int); /* memset */
extern void FUN_00259510(Obj *, M *);
extern void FUN_00142640(V3 *, M *, V3 *);

static inline void clear_m(M *m) { lib_memset(m, 0, 0x30); }
static inline void *vcall(Obj *o, int i) { return o->vt[i].fn((char *) o + o->vt[i].delta); }

void FUN_00259790(Obj *self, unsigned i, V3 *a, V3 *b) {
    V3 z;
    M buf;

    *a = *(V3 *) vcall(self, 1);
    z.x = 0;
    z.y = 0;
    z.z = 0;
    *b = z;
    if (i < 0x20) {
        FUN_0017e1f0(vcall(vcall(self, 39), 2), vcall(vcall(vcall(self, 36), 8), 11), i, a, b);
        clear_m(&buf);
        FUN_00259510(self, &buf);
        FUN_00142640(a, &buf, a);
        buf.t.x = 0;
        buf.t.y = 0;
        buf.t.z = 0;
        FUN_00142640(b, &buf, b);
    }
}
