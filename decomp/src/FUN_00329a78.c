#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char pad00[0xA0]; } Shape;

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ void *vtbl;
    char pad30[0x58];
    /* 0x88 */ Shape a;
    /* 0x128 */ Shape b;
} Morph;

extern char D_003C7CA8[];
extern char D_003C7BA0[];
extern void FMorph_v31(Morph *self);
extern void FShape_destroy(Shape *s, s32 flags);
extern void FUN_0017c7e8(void *p);

void FMorph_destroy(Morph *self, s32 flags)
{
    self->vtbl = D_003C7CA8;
    FMorph_v31(self);
    FShape_destroy(&self->b, 2);
    FShape_destroy(&self->a, 2);
    self->vtbl = D_003C7BA0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
