/* Loga o nome do objeto e o texto do handle; devolve 1. */
#include "../include/function_names.h"
typedef int s32; typedef short s16;

typedef struct {
    s16 delta;
    s16 pad;
    const char *(*fn)(void *self);
} VEntry;

typedef struct {
    char pad0[0x8];
    VEntry name;
} VTable;

typedef struct {
    VTable *vt;
} Object;

typedef struct {
    char *data;
} Rep;

typedef struct {
    Rep *rep;
} Handle;

extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003D4748[];
extern char D_003F81C0[];
extern char D_003F81C8[];

static inline const char *cstr(Handle *h)
{
    if (h->rep != 0) {
        if (h->rep->data != 0) {
            return h->rep->data;
        }
        return D_003F81C0;
    }
    return D_003F81C8;
}

s32 FUN_001a9f90(Object *self, Handle *h)
{
    const char *fmt = D_003D4748;
    VEntry *e = &self->vt->name;
    const char *name = e->fn((char *)self + e->delta);
    const char *text = cstr(h);

    debug_print(0x20, fmt, name, h->rep, text);
    return 1;
}
