#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_002e6e08;
struct VEnt { s16 delta; s16 index; V3__FUN_002e6e08 *(*fn)(void *); };
struct VMsg { s16 delta; s16 index; void (*fn)(void *, char *); };
struct Obj__FUN_002e6e08 { struct VEnt *vt; };
extern char D_003F9B90[];
extern char D_003E8310[];
extern char D_003E8328[];
void *lump_get_entry(char *, char *, s32);
void FUN_001a4640(void *, V3__FUN_002e6e08 *, f32);
void *level_script_get(void);
void *FUN_00380ef8(void *);

void FUN_002e6e08(struct Obj__FUN_002e6e08 *self)
{
    V3__FUN_002e6e08 v;
    void *h = lump_get_entry(D_003F9B90, D_003E8310, 1);
    {
        struct VEnt *e = &self->vt[1];
        v = *e->fn((char *)self + e->delta);
    }
    FUN_001a4640(h, &v, 1.0f);
    {
        void *r = FUN_00380ef8(level_script_get());
        struct VMsg *e = (struct VMsg *)*(void **)r + 4;
        e->fn((char *)r + e->delta, D_003E8328);
    }
}
