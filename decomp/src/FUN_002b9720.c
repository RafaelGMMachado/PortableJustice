/* FUN_002b9720: compoe em mtx a matriz do efeito preso ao alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Handle { void *n; } Handle;

typedef Handle *(*HandleFn)(void *);
typedef Obj *(*ObjFn)(void *);
typedef void *(*PtrFn)(void *);
typedef s32 (*IntFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef f32 (*FltFn)(void *);
typedef void (*MatFn)(void *, Mat *);

extern void *handle_target(Handle *);
extern void FUN_001430c8(Mat *, V3 *, s16, f32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_0017e048(void *, V3 *, s32, void *, f32, s32, Mat *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline Handle *h3(Obj *o) { return CALL(HandleFn, o, 3); }
static inline Obj *o38(Obj *o) { return CALL(ObjFn, o, 38); }
static inline Handle *h6(Obj *o) { return CALL(HandleFn, o, 6); }
static inline s32 i9(Obj *o) { return CALL(IntFn, o, 9); }
static inline Obj *o39(Obj *o) { return CALL(ObjFn, o, 39); }
static inline void *p2(Obj *o) { return CALL(PtrFn, o, 2); }
static inline s32 i3(Obj *o) { return CALL(IntFn, o, 3); }
static inline Obj *o36(Obj *o) { return CALL(ObjFn, o, 36); }
static inline Obj *o8(Obj *o) { return CALL(ObjFn, o, 8); }
static inline void *p11(Obj *o) { return CALL(PtrFn, o, 11); }
static inline Obj *o37(Obj *o) { return CALL(ObjFn, o, 37); }
static inline s32 i9b(Obj *o) { return CALL(IntFn, o, 9); }

/* area local compartilhada: no ramo da orientacao a matriz fica depois de pos; no outro, por cima */
typedef union Work {
    struct { V3 pos; f32 pad; Mat mat; } a;
    V3 pos;
    Mat mat;
} Work;

static inline void mzero(Mat *m) { lib_memset(m, 0, 0x30); }
static inline void place(Obj *self, Mat *m) { ((MatFn)self->vt[11].f)((char *)self + self->vt[11].d, m); }

static inline void apply(Obj *self, Mat *mtx, Mat *local)
{
    lib_memset(local, 0, 0x30);
    ((MatFn)self->vt[11].f)((char *)self + self->vt[11].d, local);
    FUN_00141618(mtx, local, mtx);
}

void StandardMaster_v12(Obj *self, Mat *mtx)
{
    Work w;
    Obj *o = handle_target(h3(self));
    Obj *t = handle_target(h6(o38(o)));

    if (i9(o38(o))) {
        w.a.pos = *CALL(PosFn, o, 1);
        FUN_001430c8(mtx, &w.a.pos, 0, 1.0f);
        { mzero(&w.a.mat); { Mat *m = &w.a.mat; place(self, m); FUN_00141618(mtx, m, mtx); } }
    } else if (p2(o39(t))) {
        void *a = p2(o39(t));
        s32 b;
        void *c;
        s32 d;

        w.pos = *CALL(PosFn, t, 1);
        b = i3(t);
        c = p11(o8(o36(t)));
        d = i9b(o37(t));
        FUN_0017e048(a, &w.pos, b, c, CALL(FltFn, t, 15), d, mtx);
        apply(self, mtx, &w.mat);
    }
}
