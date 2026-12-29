#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad00[0x10];
    /* 0x10 */ void *data;
    char pad14[0x2C];
} Texture;

typedef struct {
    char pad00[0x38];
    /* 0x38 */ Texture tex;
    /* 0x78 */ void *pixels;
} Bitmap;

extern void FUN_001b3560(Texture *t);
extern void lib_memset(void *p, s32 v, s32 n);
extern void FUN_0017c808(void *p);

void FBitmap_v31(Bitmap *self)
{
    if (self->tex.data) {
        FUN_001b3560(&self->tex);
        lib_memset(&self->tex, 0, sizeof(Texture));
    }
    if (self->pixels) {
        FUN_0017c808(self->pixels);
        self->pixels = 0;
    }
}
