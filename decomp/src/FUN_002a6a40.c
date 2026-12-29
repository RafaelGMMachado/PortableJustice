#include "../include/function_names.h"
struct VEnt { short delta; short index; float *(*fn)(void *); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Handle { int ref; } Handle;
extern Handle D_003FBB40;
extern Handle D_003FBB44;
void handle_set(Handle *, Obj *);

void FUN_002a6a40(Obj *self) {
    if (*self->vt[1].fn((char *)self + self->vt[1].delta) > 120.0f) {
        handle_set(&D_003FBB40, self);
    } else {
        handle_set(&D_003FBB44, self);
    }
}
