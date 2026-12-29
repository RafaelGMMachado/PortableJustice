#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32;

struct VEnt { s16 delta; s16 index; void (*fn)(); };
typedef struct Sink { struct VEnt *vt; } Sink;
typedef struct Obj { char pad0[4]; } Obj;

asm(".extern D_003F7D94, 4");
extern Obj *D_003F7D94;
extern char D_003F7DB8[];
extern char D_003F7DC0[];

char *FUN_001889d8(Obj *, char *, s32);
void *level_script_get(void);
Sink *FUN_00380ef8(void *);
void lib_sprintf(char *, char *, char *);

typedef void (*PrintFn)(void *, char *);

static inline void print(char *s)
{
    Sink *o = FUN_00380ef8(level_script_get());
    struct VEnt *e = &o->vt[4];
    ((PrintFn)e->fn)((char *)o + e->delta, s);
}

void FUN_00185250(Obj *self, s32 raw)
{
    char buf[0xA0];
    char *s;
    s32 i = 0;

    D_003F7D94 = self;
    while ((s = FUN_001889d8(self, D_003F7DB8, i)) != 0) {
        if (raw != 0) {
            i++;
            print(s);
        } else {
            lib_sprintf(buf, D_003F7DC0, s);
            i++;
            print(buf);
        }
    }
    D_003F7D94 = 0;
}
