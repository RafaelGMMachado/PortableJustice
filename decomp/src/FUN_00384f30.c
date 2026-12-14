typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Vec {
    void *data; /* 0x00 */
    u32 count;  /* 0x04 */
    u32 cap;    /* 0x08 */
};

extern void *FUN_0017b4b8(void *, s32);

void FUN_00384f30(struct Vec *self, u32 cap) {
    self->cap = cap;
    self->data = FUN_0017b4b8(self->data, cap * 4);
    if (self->cap < self->count) {
        self->count = self->cap;
    }
}
