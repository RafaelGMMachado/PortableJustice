typedef int s32;
typedef struct Obj { char pad000[0x490]; s32 state; char pad494[0x14]; char anim[1]; } Obj;
extern s32 D_003FBC98;
extern s32 D_003FBC9C;
extern s32 D_003FBCA4;
extern void FUN_00186828(Obj *, void *, s32, s32, s32, s32);
extern void FUN_002cc230(Obj *, s32);

void FUN_002e3350(Obj *self)
{
    if (self->state >= D_003FBC98) {
        if (self->state < D_003FBC9C)
            FUN_00186828(self, self->anim, 0, 0, 0, 0);
    }
    if (self->state == D_003FBCA4)
        FUN_002cc230(self, 0);
}
