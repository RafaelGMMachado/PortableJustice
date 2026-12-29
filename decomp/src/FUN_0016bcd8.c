#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; char *(*fn)(void *); } VE;
typedef struct Obj { char pad0[0x52C]; int f52C; char pad530[0x640 - 0x530]; int f640; char pad644[0x64C - 0x644]; VE *vt; } Obj;
typedef struct WE { s16 delta; s16 index; void (*fn)(void *, char *); } WE;
typedef struct Sink { WE *vt; } Sink;

extern char D_003CF9E0[];
extern char D_003F7AA0[];
extern int D_003F736C;
extern void debug_print(int, const char *, ...);
extern void *level_script_get(void);
extern Sink *FUN_00380ef8(void *);

static inline char *getName(Obj *o)
{
    return o->vt[14].fn((char *)o + o->vt[14].delta);
}

void FUN_0016bcd8(Obj *self, int id)
{
    if (id != 0 && self->f640 != id) {
        if (getName(self) != 0 && *(signed char *)getName(self) != 0) {
            Sink *s;
            WE *e;
            debug_print(4, D_003CF9E0, getName(self) ? getName(self) : D_003F7AA0, self->f52C, D_003F736C);
            s = FUN_00380ef8(level_script_get());
            e = &s->vt[4];
            e->fn((char *)s + e->delta, getName(self));
        }
    }
    self->f640 = id;
}
