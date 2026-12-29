#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Ref {
    char pad[0xC];
    void *obj;              /* 0x0C */
} Ref;

typedef struct Handle {
    Ref *ref;
} Handle;

typedef struct Entry {
    Handle target;          /* 0x00 */
    V3 pos;                 /* 0x04 */
    Handle other;           /* 0x10 */
    u16 f14;
    u8 f16;
    u8 f17;
} Entry;

typedef struct List {
    Entry e[10];            /* 0x00 */
    s32 fF0;
    s32 next;               /* 0xF4 */
    s32 count;              /* 0xF8 */
} List;

extern void handle_set(Handle *h, void *obj);
extern void debug_print(s32 level, char *fmt, ...);
extern char D_003D2028[];

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline s32 handle_is(Handle *h, void *obj)
{
    Ref *r = h->ref;
    s32 eq = 0;

    if ((!r && !obj) || (r && r->obj == obj))
        eq = 1;
    return eq;
}

void FUN_00196340(List *self, void *obj, void *other, u16 a, u8 b)
{
    s32 i;
    V3 pos;

    for (i = 0; i < 10; i++) {
        if (handle_is(&self->e[i].target, obj))
            return;
    }
    if (self->count < 10) {
        handle_set(&self->e[self->next].target, obj);
        v3_zero(&pos);
        self->e[self->next].pos = pos;
        handle_set(&self->e[self->next].other, other);
        self->e[self->next].f14 = a;
        self->e[self->next].f16 = b;
        self->e[self->next].f17 = 0;
        self->next++;
        self->count++;
        if (self->next == 10)
            self->next = 0;
    } else {
        debug_print(0x40000, D_003D2028);
    }
}
