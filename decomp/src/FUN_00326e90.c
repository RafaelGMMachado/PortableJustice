#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ s32 unk04[15];
} Header;

typedef struct {
    char pad00[0x30];
    /* 0x30 */ f32 width;
    /* 0x34 */ f32 height;
    /* 0x38 */ Header header;
    /* 0x78 */ Header *data;
    char pad7C[4];
    /* 0x80 */ s64 size;
} Bitmap;

extern void *FUN_0017c7a0(s32 size);
extern void *lib_memcpy(void *dst, const void *src, s32 n);
extern void sprite_relocate_block(Header *h);
extern f32 FUN_0019c1f0(f32 v);
extern f32 FUN_0019c268(f32 v);

void FUN_00326e90(Bitmap *self, const u8 *src, s64 size)
{
    Header *h;

    self->size = size;
    self->data = FUN_0017c7a0((s32)size);
    lib_memcpy(self->data, src, (s32)size);
    h = self->data;
    sprite_relocate_block(h);
    self->header = *h;
    self->width = FUN_0019c1f0((f32)self->header.width);
    self->height = FUN_0019c268((f32)self->header.height);
}
