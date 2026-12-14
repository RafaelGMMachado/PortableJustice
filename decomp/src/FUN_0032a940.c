/* Libera o buffer e o objeto filho. Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u8 pad00[8];
    s32 field8;
    void *obj;          /* 0x0C */
    u8 pad10[0x4C4 - 0x10];
    void *buffer;       /* 0x4C4 */
    s32 size;           /* 0x4C8 */
} Self;

extern void FUN_00328470(Self *self);
extern void FUN_0017c808(void *p);
extern void FUN_003316c8(void *p);
extern void FUN_00331278(void *p, s32 flags);

void FUN_0032a940(Self *self)
{
    FUN_00328470(self);
    if (self->buffer != 0) {
        FUN_0017c808(self->buffer);
        self->buffer = 0;
        self->size = 0;
    }
    if (self->obj != 0) {
        FUN_003316c8(self->obj);
        if (self->obj != 0)
            FUN_00331278(self->obj, 3);
        self->obj = 0;
        self->field8 = 0;
    }
}
