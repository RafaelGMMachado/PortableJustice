#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct Obj Obj;

typedef struct VTbl {
    u8 pad0[0x8];
    s16 d08;
    u8 pad0A[2];
    V3 *(*f0C)(void *);   /* 0x0C */
    u8 pad10[0x8];
    s16 d18;
    u8 pad1A[2];
    s32 (*f1C)(void *);   /* 0x1C */
} VTbl;

struct Obj {
    VTbl *vt;
};

typedef struct Alvo {
    u8 pad0[0xC];
    void *obj;            /* 0x0C */
} Alvo;

typedef struct Hit {
    Alvo *p;
    s32 pad[3];
} Hit;

typedef struct Self {
    s32 f0;
    void *h;              /* 0x04 */
} Self;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, Hit *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, Hit *, s32, s32, f32, f32, f32);
#endif
extern void handle_set(void **, void *);
extern void list_free_all(void *);

static inline V3 *obj_pos(Obj *o)
{
    return o->vt->f0C((u8 *)o + o->vt->d08);
}

static inline s32 obj_ang(Obj *o)
{
    return o->vt->f1C((u8 *)o + o->vt->d18);
}

void FUN_00303048(Self *self, Obj *obj)
{
    Hit h;
    V3 pos;

    {
        s64 cor = (((s64)0x8002 << 20) | 0x8080) << 2;
        h.p = 0;
        FUN_00181bb8(&cor);
    }
    pos = *obj_pos(obj);
#ifdef __mips__
    FUN_00322300(&pos, obj_ang(obj), 500.0f, -1.0f, (s64)0x8000 << 20, &h, 0, 0.0f, 1);
#else
    FUN_00322300(&pos, obj_ang(obj), (s64)0x8000 << 20, &h, 0, 1, 500.0f, -1.0f, 0.0f);
#endif
    FUN_00181bd0();
    if (h.p != 0) {
        handle_set(&self->h, h.p->obj);
    }
    list_free_all(&h);
}
