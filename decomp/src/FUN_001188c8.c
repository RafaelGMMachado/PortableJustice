typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

asm(".extern D_003FA160, 4");
struct Obj__FUN_001188c8 {
    s32 f0;
    f32 y;
    f32 h;
    char padc[8];
    f32 f14;
    char pad18[0x14];
    s32 timer;
    char pad30[4];
    s32 f34;
    s32 f38;
    s32 f3c;
    char pad40[8];
    s32 f48;
    s32 f4c;
};
extern void *D_003FA160;
void FUN_0032f790(void *);

void FUN_001188c8(struct Obj__FUN_001188c8 *self)
{
    if (self->f38) {
        if (!self->f3c) {
            self->y -= 0.333f;
            if (self->y + self->h < self->f48) {
                self->y = self->f4c + self->f14;
                if (self->f34) {
                    self->timer = 0;
                    self->f3c = 1;
                }
            }
        } else if (self->f34) {
            if (++self->timer > 600) {
                *&self->f34 = 0;
                FUN_0032f790(D_003FA160);
            }
        }
    }
}
