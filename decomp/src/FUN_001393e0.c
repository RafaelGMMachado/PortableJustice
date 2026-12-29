/* FUN_001393e0: desenha um objeto em cada um dos 25 ossos listados do ator.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Part {
    char p0[0x4A];
    s8 layer;               /* 0x4A */
} Part;

typedef struct Obj {
    s32 x0;
    Handle h;               /* 0x004 */
    s32 x8;
    Part *part;             /* 0x00C */
    s32 tex;                /* 0x010 */
    s32 bones[25];          /* 0x014 */
    V3 rot[25];             /* 0x078 */
} Obj;

typedef Actor *(*ObjFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s16 (*AngFn)(void *);
typedef f32 (*FloatFn)(void *);

extern Actor *handle_target(Handle *h);
extern void *lib_memset(void *dst, s32 c, s32 n);
extern void FUN_00140fb0(Mat *m);
extern void FUN_00180f88(Actor *model, Actor *pose, BYREF(V3) pos, s16 angle, s32 bone, V3 *out, f32 *outY, Mat *mat, f32 scale);
extern void FUN_00142168(Mat *m, f32 x, f32 y, f32 z);
extern void FUN_00142388(Mat *m, f32 x, f32 y, f32 z);
extern s32 gs_send_registers(Part *part, s32 tex, s32 a2, BYREF(V3) v, Mat *m, s32 t1, s32 layer, s32 t3, s32 st);
struct X_;

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline Actor *get_obj(Actor *a, s32 n) {
    VE *e = VENT(a, n);
    return ((ObjFn)e->f)(THIS(a, e));
}

static inline void mat_init(Mat *m) {
    lib_memset(m, 0, 0x30);
    FUN_00140fb0(m);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void LoogieStuckOnYouEffect_v1(Obj *self) {
    s32 i;

    for (i = 0; i < 25; i++) {
Handle *h1 = &self->h;
        Mat m;
        V3 ofs;
        V3 pos;
        f32 y;
        Actor *model;
        Actor *pose;
        s16 angle;

        mat_init(&m);
        v3_zero(&ofs);
        model = get_obj(get_obj(handle_target(&self->h), 39), 2);
        pose = get_obj(get_obj(get_obj(handle_target(&self->h), 36), 8), 11);
        {
            Actor *a = handle_target(&self->h);
            VE *e = VENT(a, 1);
            pos = *((PosFn)e->f)(THIS(a, e));
        }
        {
            Actor *a = handle_target(&self->h);
            VE *e = VENT(a, 3);
            angle = ((AngFn)e->f)(THIS(a, e));
        }
        {
V3 *po = &ofs; s32 bn = self->bones[i]; f32 *py = &y; Actor *a = handle_target(&self->h); VE *e = VENT(a, 15);
            FUN_00180f88(model, pose, BYREF_ARG(pos), angle, self->bones[i], po, py, 0, ((FloatFn)e->f)(THIS(a, e)));
        }
        FUN_00142168(&m, ofs.x, ofs.y, ofs.z);
        FUN_00142388(&m, self->rot[i].x, self->rot[i].y, self->rot[i].z);
        v3_zero(&pos);
        
#undef bn
{ Part *pp = self->part; gs_send_registers(pp, self->tex, 0, BYREF_ARG(pos), &m, 0, pp->layer, 0, 0); }
    }
}
