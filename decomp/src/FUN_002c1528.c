/* Solta os itens que o personagem carrega, um objeto por bit (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Enemy { VEnt *vt; char pad4[0xCC - 4]; s32 xCC; } Enemy;
typedef struct Item { char pad0[8]; f32 x8; } Item;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00143018(Mat43 *, V3 *, s32);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *Prop_construct_0029c728(void *, V3 *, void *, void *, s64, s32, Mat43 *);
#else
extern Item *Prop_construct_0029c728(void *, V3 *, void *, void *, TargetMask, s32, Mat43 *);
#endif

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}
typedef s64 (*BitsFn)(void *);
static inline s64 v_bits(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((BitsFn)e->fn)((char *)o + e->delta); }

void FUN_002c1528(Enemy *self)
{
    s32 i;

    if (self->xCC) {
        Mat43 m;
        V3 pos;
        s64 bits;

        v_set1(v_obj(self, 39), 9, 4);
        lib_memset(&m, 0, sizeof(m));
        pos = *v_pos(self);
        FUN_00143018(&m, &pos, v_int(self, 3));
        for (i = 0, bits = v_bits(v_obj(self, 39), 6); bits != 0; bits >>= 1, i++) {
            if (bits & 1) {
                void *mem = FUN_0017b380(0x190);
                Item *it;
                void *a;

                pos = *v_pos(self);
                a = v_obj(v_obj(self, 39), 2);
                it = Prop_construct_0029c728(mem, &pos, a, v_obj(v_obj(self, 39), 4), (s64)1 << i, 0, &m);
                it->x8 = v_flt(self, 5);
            }
        }
    }
    v_set1(v_obj(self, 39), 9, 2);
}
