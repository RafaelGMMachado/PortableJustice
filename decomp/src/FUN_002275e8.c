typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEntry;

typedef struct Obj {
    u8 pad0[0x2C];
    VEntry *vt; /* 0x2C */
    s32 state;  /* 0x30 */
} Obj;

extern char D_003DDC58[];
extern void FUN_00380ec0(s32, const char *, ...);
extern void FUN_00227820(Obj *);
extern void FUN_00227cf0(Obj *);
extern void FUN_00228220(Obj *);

void FUN_002275e8(Obj *self, V3 v)
{
    switch (self->state) {
    case 0:
        FUN_00227820(self);
        break;
    case 1:
        FUN_00227cf0(self);
        break;
    case 2:
        FUN_00228220(self);
        break;
    default:
        FUN_00380ec0(0x800, D_003DDC58);
        self->vt[2].f((u8 *)self + self->vt[2].d);
        break;
    }
}
