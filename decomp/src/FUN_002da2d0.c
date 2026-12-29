#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct {
    VEnt *vt;
} Base;

typedef struct {
    VEnt *vt;
    u8 pad4[0x4B4 - sizeof(VEnt *)];
    f32 f4B4;
    s32 pad4B8;
    f32 f4BC;
    f32 f4C0;
    f32 f4C4;
    u8 pad4C8[0x510 - 0x4C8];
    void *fx;
} Obj;

typedef f32 (*FFn)(void *);
typedef void *(*PFn)(void *);
typedef void (*SetI)(void *, s32);
typedef void (*SetF)(void *, f32);

extern void FUN_0013bde8(Obj *self);
extern void *FUN_0017b380(u32 size);
extern void *boss_StaticTesseract_construct(void *mem, void *tmpl);
extern void FUN_002df3f0(Obj *self, s32 arg);
extern void FUN_002da458(Obj *self);
extern char D_006CBE30[];

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)
#define VFN(t, o, i) ((t)(o)->vt[i].fn)

static inline Base *part(Obj *self) { return VFN(PFn, self, 36)(VSELF(self, 36)); }
static inline Base *sub(Base *b) { return VFN(PFn, b, 13)(VSELF(b, 13)); }

void FUN_002da2d0(Obj *self)
{
    Base *s;

    self->f4B4 = VFN(FFn, self, 7)(VSELF(self, 7));
    self->f4BC = VFN(FFn, self, 15)(VSELF(self, 15));
    self->f4C0 = VFN(FFn, self, 5)(VSELF(self, 5));
    self->f4C4 = VFN(FFn, self, 7)(VSELF(self, 7));
    FUN_0013bde8(self);
    self->fx = boss_StaticTesseract_construct(FUN_0017b380(0x180), D_006CBE30);
    s = sub(part(self));
    VFN(SetI, s, 8)(VSELF(s, 8), 0xFFFE);
    s = sub(part(self));
    VFN(SetF, s, 6)(VSELF(s, 6), 12000.0f);
    s = sub(part(self));
    VFN(SetF, s, 10)(VSELF(s, 10), 1000.0f);
    FUN_002df3f0(self, 0);
    FUN_002da458(self);
}
