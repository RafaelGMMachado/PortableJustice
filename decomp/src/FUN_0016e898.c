#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 i; s8 *(*f)(); } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Obj {
    char pad[0x64C];
    char *vt;
    s32 val;
} Obj;
typedef struct Res { s32 a; s32 b; } Res;

extern s32 D_003F78D4[1];
extern char D_003CFCE0[];
extern Res *lump_find_entry(s32 a, s8 *name, s32 f);
extern void debug_print(s32 a, char *b, s8 *c);

static inline s8 *get_name(Obj *o)
{
    VE *e = (VE *)(o->vt + 0xA0);
    return e->f((char *)o + e->d);
}

void HUDBriefMessage_v21(Obj *self) {
    if (self->val == 0) {
        if (*get_name(self) != 0) {
            Res *r = lump_find_entry(D_003F78D4[0], get_name(self), 1);
            if (r == 0) {
                debug_print(0x800, D_003CFCE0, get_name(self));
            } else {
                self->val = r->b;
            }
        }
    }
}
