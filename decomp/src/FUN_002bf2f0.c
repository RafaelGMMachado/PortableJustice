#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Stat Stat;
typedef struct Actor Actor;
typedef struct VStat { s16 delta; s16 index; f32 (*fn)(void *); } VStat;
typedef struct VActor { s16 delta; s16 index; Stat *(*fn)(void *); } VActor;
struct Stat { VStat *vt; };
struct Actor { VActor *vt; };
typedef struct Hit { Actor *owner; } Hit;
typedef struct Obj { s32 f0; s32 f4; } Obj;
s32 StandardAnimation_v2(void *list, Hit *hit, f32 v);

void AnimationOnlyBehavior_v2(Obj *self, Hit *hit) {
    s32 *m = &self->f4;
    Actor *a = hit->owner;
    VActor *ea = &a->vt[42];
    Stat *s = ea->fn((char *)a + ea->delta);
    VStat *es = &s->vt[13];

    StandardAnimation_v2(m, hit, es->fn((char *)s + es->delta));
}
