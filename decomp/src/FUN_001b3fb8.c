#include "../include/function_names.h"
typedef struct V3 { float x, y, z; } V3;
typedef struct VEnt { short delta; short index; V3 *(*fn)(void *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Area {
    char p0[0x58];
    float minX;
    float minY;
    float maxX;
    float maxY;
} Area;

static __inline__ V3 *pos_of(Obj *o)
{
    VEnt *e = &o->vt[1];
    return e->fn((char *)o + e->delta);
}

int Trigger_v45(Area *area, Obj *o)
{
    int r = 0;

    if (area->minX <= pos_of(o)->x && area->minY <= pos_of(o)->y && pos_of(o)->x <= area->maxX &&
        pos_of(o)->y <= area->maxY) {
        r = 1;
    }
    return r;
}
