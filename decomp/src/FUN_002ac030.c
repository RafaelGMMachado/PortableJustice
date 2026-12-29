/* Cria um projetil a partir do alvo guardado no handle e avisa o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
typedef struct VEnt { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
typedef struct VEntF { s16 delta; s16 index; f32 (*fn)(void *); } VEntF;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Self {
    VEnt *vt;
    char pad4[0xD4];
    Handle target;      /* 0xD8 */
} Self;

extern void *lib_memset(void *p, s32 c, s32 n);
extern void FUN_00259510(void *o, Mat43 *m);
extern void *FUN_0017b380(s32 n);
extern Obj *handle_target(Handle *h);
extern void PhProp_construct_0029e5e0(void *o, V3 *pos, f32 scale, Mat43 *m, void *a, void *b, s32 c, s32 d);
extern void FUN_00182110(void *o);

static inline void *vcall(Obj *o, s32 i) {
    VEnt *e = &o->vt[i];
    return e->fn((char *)o + e->delta);
}

static inline f32 vcallf(Self *o, s32 i) {
    VEntF *e = &((VEntF *)o->vt)[i];
    return e->fn((char *)o + e->delta);
}

void FUN_002ac030(Self *self) {
    Handle *h = &self->target;

    if (h->p != 0) {
        Mat43 m;
        V3 pos;
        void *shot;

        lib_memset(&m, 0, sizeof(m));
        FUN_00259510(self, &m);
        pos = *(V3 *)vcall((Obj *)self, 1);
        pos.z += vcallf(self, 7);
        shot = FUN_0017b380(0x248);
        PhProp_construct_0029e5e0(shot, &pos, 1.0f, &m, vcall(vcall(handle_target(h), 39), 2), vcall(vcall(handle_target(h), 39), 4), 1, 0x830A);
        FUN_00182110(handle_target(h));
    }
}
