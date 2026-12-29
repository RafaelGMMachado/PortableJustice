/* Chama FUN_0018b2c0 e, se o objeto mudou, publica a matriz dele na tabela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 m[16]; } Matrix;
typedef struct { s32 f0; s32 index; s32 f8[4]; Matrix matrix; } Sprite;

extern Matrix D_00656C80[];

extern void FUN_0018b2c0(Sprite *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 lib_memcmp(const void *a, const void *b, u32 size);

void FUN_0018b530(Sprite *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, f32 x, f32 y, f32 z, s32 h,
                  s32 i, s32 j, s32 k, s32 l)
{
    Sprite old = *self;

    FUN_0018b2c0(self, a, b, c, d, e, f, g, x, y, z, h, i, j, k, l);
    if (self->index != -1 && lib_memcmp(&old, self, sizeof(Sprite)) != 0) {
        D_00656C80[self->index] = self->matrix;
    }
}
