#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline s32 get_i(Obj *o) { Obj *a = GET(o, 39); return ((IntFn)a->vt[8].fn)(VTHIS(a, 8)); }
static inline f32 get_cur(Obj *o) { Obj *a = GET(o, 41); return ((FltFn)a->vt[11].fn)(VTHIS(a, 11)); }
static inline f32 get_max(Obj *o) { Obj *a = GET(o, 41); return ((FltFn)a->vt[9].fn)(VTHIS(a, 9)); }
#define PUT(T, v) *(T *)p = (v); p += 4
s32 BehaviorlessTileActor_v28(Obj *self, char *p)
{
    char *start = p;
    PUT(s32, get_i(self));
    PUT(f32, get_cur(self) / get_max(self));
    return p - start;
}
