#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
typedef struct VGet { s16 delta; s16 index; s32 (*fn)(void *); } VGet;
typedef struct VSet { s16 delta; s16 index; void (*fn)(void *, s16); } VSet;
typedef struct VTable { VGet pad[3]; VGet get; VSet set; } VTable;
struct Obj { VTable *vt; };

void HomingBatarangEffect_v3(Obj **ref) {
    Obj *o = *ref;
    VSet *set = &o->vt->set;
    char *p = (char *)o + set->delta;

    set->fn(p, o->vt->get.fn((char *)o + o->vt->get.delta) + 3000);
}
