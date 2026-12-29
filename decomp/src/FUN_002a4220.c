#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; void (*fn)(void *); } VVoid;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; s64 (*fn)(void *); } VLong;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFloat;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;

typedef struct Self {
    Obj base;
    char pad4[0x138];
    char f13C[0x2C];
    s32 draw;          /* 0x168 */
    s32 draw2;         /* 0x16C */
} Self;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(Self *, Mtx *);
#ifdef __mips__
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mtx *, void *, s64, s32, s32);
#else
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mtx *, void *, int, s32, s32);
#endif
#ifdef __mips__
extern void FUN_001804c8(void *, f32, f32, s32, Mtx *, s64, void *, s32);
#else
extern void FUN_001804c8(f32, f32, void *, s32, Mtx *, int, void *, s32);
#endif

static inline Obj *vobj(Obj *o, s32 off) {
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void vvoid(Obj *o, s32 off) {
    VVoid *e = (VVoid *)(o->vt + off);

    e->fn((char *)o + e->delta);
}

static inline void *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline s64 vlong(Obj *o, s32 off) {
    VLong *e = (VLong *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vfloat(Obj *o, s32 off) {
    VFloat *e = (VFloat *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

/* Desenho de um objeto animado, com um segundo passe opcional. Nomes são hipóteses. */
void SimpleAnimatedObject_v24(Self *self)
{
    vvoid(vobj(&self->base, 0x150), 0x38);
    if (self->draw) {
        Mtx mtx;
        Mtx *m = &mtx;
        void *anim;
        void *tex;
        V3 pos;

        lib_memset(m, 0, sizeof(Mtx));
        FUN_00259510(self, m);
        anim = vptr(vobj(&self->base, 0x138), 0x10);
        tex = vptr(vobj(&self->base, 0x138), 0x20);
        pos = *vpos(&self->base, 8);
        gs_send_registers(anim, tex, 3, &pos, m, self->f13C, vlong(vobj(&self->base, 0x138), 0x30), 0, 0);
        if (self->draw2) {
            anim = vptr(vobj(&self->base, 0x138), 0x10);
#ifdef __mips__
            FUN_001804c8(anim, vfloat(vobj(&self->base, 0x138), 0x80),
                         vfloat(&self->base, 0x28) * vfloat(&self->base, 0x78), 3, m,
                         vlong(vobj(&self->base, 0x138), 0x30), self->f13C, 0);
#else
            FUN_001804c8(vfloat(vobj(&self->base, 0x138), 0x80), vfloat(&self->base, 0x28) * vfloat(&self->base, 0x78), anim, 3, m, vlong(vobj(&self->base, 0x138), 0x30), self->f13C, 0);
#endif
        }
    }
}
