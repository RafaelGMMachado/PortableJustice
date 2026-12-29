typedef unsigned char u8; typedef short s16;
typedef int s32; typedef float f32;

typedef struct Obj {
    char pad0[0x10];
    u8 b10, b11, b12, b13, b14, b15, b16, b17;
    s16 x, y, z;
    u8 b1e, b1f, b20;
    char pad21[0x58 - 0x21];
    char sprite[1];
} Obj;

extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

void FUN_00265410(Obj *self)
{
    FUN_0018b530(self->sprite, self->b10, self->b11, self->b12, self->b13, self->b14, self->b15, self->b16,
                 self->x, self->y, self->z, self->b17, self->b1e, self->b1f, self->b20, 0);
}
