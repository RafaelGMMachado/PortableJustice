typedef int s32; typedef float f32;
typedef struct Obj {
    char pad0[0x490];
    s32 state;
} Obj;
extern f32 D_003FBCA8;
extern void FUN_002cb8b0(Obj *);
extern f32 FUN_002ca258(Obj *);
extern void FUN_002cc090(Obj *, f32);
extern void FUN_002cbff8(Obj *);
extern s32 FUN_002cb490(Obj *);
extern void FUN_002e2a80(Obj *);

void FUN_002e3418(Obj *self)
{
    FUN_002cb8b0(self);
    if (self->state == 0x1E) {
        if (D_003FBCA8 < FUN_002ca258(self))
            FUN_002cc090(self, 1.2f);
        else
            FUN_002cbff8(self);
    }
    if (FUN_002cb490(self))
        FUN_002e2a80(self);
}
