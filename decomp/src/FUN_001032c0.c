/* Comando de script: cria um emissor na posição de um objeto, somada a um deslocamento. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 delta;
    s16 pad;
    V3 *(*fn)(void *self);
} VEntry;

typedef struct {
    VEntry *vt;
} Obj;

extern char *D_003A4D00[];
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern void *FUN_0019d240(void *tmp);
extern Obj *FUN_00184158(void *name);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 script_addParticleOnObject(void *ctx, s32 *args)
{
    V3 pos;
    V3 vel;
    char tmp[0x110];
    Obj *o;
    VEntry *e;
    V3 *p;

    v3_set(&pos, args[3], args[4], args[5]);
    v3_set(&vel, args[6] / 1000.0f, args[7] / 1000.0f, args[8] / 1000.0f);
    FUN_0019d198(tmp, ctx, args[2]);
    o = FUN_00184158(FUN_0019d240(tmp));
    e = &o->vt[1];
    p = e->fn((char *)o + e->delta);
    pos.x += p->x;
    pos.y += p->y;
    pos.z += p->z;
    if (args[1] == -1)
        particle_add(D_003A4D00[0], &pos, &vel, 0.0f);
    else
        particle_add(D_003A4D00[args[1]], &pos, &vel, 0.0f);
    return 0;
}
