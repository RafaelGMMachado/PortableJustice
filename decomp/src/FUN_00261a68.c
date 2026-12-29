#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 m[9]; V3 t; } M34;

extern void FUN_0017e1f0(void *model, void *pose, u32 bone, V3 *pos, V3 *dir);
extern void *lib_memset(void *p, s32 c, s32 n); /* memset */
extern void FUN_00259510(void *o, M34 *m);
extern void FUN_00142640(V3 *out, M34 *m, V3 *v);
extern void face_sprite_add(BYREF(V3) pos, f32 a, f32 radius, s32 r, s32 g, s32 b, s32 alpha, s32 life, s16 ang, s32 kind);
extern u32 D_003F7370;
extern s32 D_003FAA5C;

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void m34_clear(M34 *m) { lib_memset(m, 0, 0x30); }
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

/* Comando de script: luz no osso args[2] do ator, raio args[3] de 0 a 50 (nomes sao hipoteses). */
s32 FUN_00261a68(void *ctx, s32 *args) {
    Handle h;
    V3 pos;
    M34 m;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        Obj *model;

        v3_zero(&pos);
        model = vget(vget(FUN_00393d48(&h), 39), 2);
        FUN_0017e1f0(model, vget(vget(vget(FUN_00393d48(&h), 36), 8), 11), args[2], &pos, 0);
        m34_clear(&m);
        FUN_00259510(FUN_00393d48(&h), &m);
        FUN_00142640(&pos, &m, &pos);
        {
            s32 lo = 0;
            s32 size = args[3];
            s32 hi = 50;

            face_sprite_add(BYREF_ARG(pos), 0.0f, (f32)*imin(&hi, imax(&lo, &size)) * 1000.0f, args[4], args[5], args[6], args[7], D_003FAA5C, (s16)(D_003F7370 << 9), 3);
        }
    }
    return 0;
}
