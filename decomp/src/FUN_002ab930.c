#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Handle { s32 id; u16 age; } Handle;
typedef struct Obj { char pad0[0x160]; Handle h; } Obj;
void *handle_target(Handle *h);
void handle_set(Handle *h, void *obj);
void FUN_002ca790(void *obj, s32 a, s32 b);

void FUN_002ab930(Obj *self) {
    Handle *h = &self->h;
    s32 lim = 60;

    if (self->h.id != 0 && lim < self->h.age) {
        FUN_002ca790(handle_target(h), 3, 0);
        handle_set(h, 0);
    }
}
