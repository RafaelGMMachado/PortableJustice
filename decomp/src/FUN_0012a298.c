#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; char p4[0x364]; void *pad; } Obj;
typedef struct Player { char p0[0x6C]; Obj *obj; } Player;
typedef struct Pad { char p0[0x10]; u32 buttons; } Pad;

struct Self {
    char p0[0xC];
    V3 pos;           /* 0x0C */
    s16 count;        /* 0x18 */
    char p1A[2];
    s32 done;         /* 0x1C */
};

extern Player D_006C2D60;

extern s64 actor_get_flags(Obj *);
extern f32 sqrtf(f32);        /* FUN_0036e610 */
extern Pad *player_pad_input(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

s32 EffectSpecialText_v2(struct Self *self)
{
    V3 d;

    if (D_006C2D60.obj == 0) {
        return 0;
    }
    if (actor_get_flags(D_006C2D60.obj) & 0x800000) {
        return 0;
    }
    v3_sub(&d, VC(V3 *, D_006C2D60.obj, 1), &self->pos);
    if (sqrtf(d.x * d.x + d.y * d.y) < 60.0f && !self->done) {
        u32 b = player_pad_input(D_006C2D60.obj->pad)->buttons;

        b &= 0xFFFF06FF;

        if (b & 0x80) {
            self->count++;
        } else if (b & 0x70) {
            self->count = 0;
        }
        if (self->count >= 99) {
            self->done = 1;
        }
    }
    return 1;
}
