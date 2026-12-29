#include "../include/function_names.h"
typedef signed char s8; typedef signed short s16; typedef int s32; typedef float f32;
typedef struct Info { s32 f0; s32 size; } Info;
typedef struct Obj {
    char pad000[0x88]; s8 kind; char pad089[3]; f32 sx; f32 sy; char pad094[4]; f32 sz;
    char pad09C[4]; char anim[0xE2 - 0xA0]; s16 alpha; Info *info; char pad0E8[0xFC - 0xE8]; f32 width;
} Obj;
extern void FUN_001731d0(void *);
extern void FUN_00112788(Obj *);

s32 CheckPoint_v27(Obj *self, const s8 *p)
{
    const s8 *start = p;

    s8 c;

    p++;
    c = p[-1];

    self->kind = c;
    if (c != 0) {
        FUN_001731d0(self->anim);
        FUN_00112788(self);
        self->width = self->info->size;
        self->alpha = 0x80;
        self->sy = 1.0f;
        self->sx = 1.0f;
        self->sz = 1.0f;
    }
    return p - start;
}
