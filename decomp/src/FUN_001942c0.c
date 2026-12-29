typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VT {
    char p0[8]; s16 adj0; s16 pad0; s32 (*fn0)(void *);
    char p1[0x18]; s16 adj1; s16 pad1; f32 (*fn1)(void *);
};
struct Obj { struct VT *vt; };
#ifdef __mips__
void FUN_00193de8(f32, s32, s32, s32, s32);

s32 FUN_001942c0(s32 arg0, s32 arg1, struct Obj *arg2, u16 arg3) {
    s32 t;

    t = arg2->vt->fn0((char *)arg2 + arg2->vt->adj0);
    FUN_00193de8(arg2->vt->fn1((char *)arg2 + arg2->vt->adj1), arg0, arg1, t, arg3);
    return arg0;
}
#else  /* no PC, quem chama espera a struct devolvida; a de FUN_00193de8 é maior */
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 pos; s32 cell; } Spot;
Spot FUN_00193de8(f32, void *, void *, u16);

V3 FUN_001942c0(void *self, struct Obj *target, u16 mask)
{
    void *to = ((void *(*)(void *))target->vt->fn0)((char *)target + target->vt->adj0);

    return FUN_00193de8(target->vt->fn1((char *)target + target->vt->adj1), self, to, mask).pos;
}
#endif
