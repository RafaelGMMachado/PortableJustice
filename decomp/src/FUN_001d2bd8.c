#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F736C, 4");

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Actor {
    char *vt;
    char pad[0x364];
    s32 type;
} Actor;

typedef struct Item {
    s32 a;
    s32 b;
    char *vt;
} Item;

typedef struct { s32 kind; char pad[0xB4]; } Entry;
extern Entry D_006C2D60[];
extern s32 D_003F736C;
extern s32 D_003F8A10[1];
extern void *Power_EffectShapeShift_type(void);

static inline void *get_list(Actor *a)
{
    VE *e = VENT(a, 0x150);
    return e->f((char *)a + e->d);
}

static inline Item *find_item(Actor *a)
{
    void *obj = get_list(a);
    VE *e = VENT(obj, 0x20);
    char *self = (char *)obj + e->d;
    return (Item *)e->f(self, Power_EffectShapeShift_type());
}

void FUN_001d2bd8(Actor **arg0)
{
    Actor *a = *arg0;
    if (D_006C2D60[a->type].kind == 1) {
        Item *it = find_item(a);
        if (it != 0) {
            VE *e;
            D_003F8A10[0] = D_003F736C;
            e = (VE *)(it->vt + 0xA8);
            ((PFI)e->f)((char *)it + e->d, 3);
        }
    }
}
