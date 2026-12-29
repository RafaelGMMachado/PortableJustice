/* Copia as linhas de uma imagem de 16 bits para o buffer de trabalho. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    s16 x, y, w, h;
} Image;

typedef struct {
    u8 pad00[0x6C];
    s32 enabled;            /* 0x6C */
    s32 frozen;             /* 0x70 */
    u8 pad74[0xC];
    Image *image;           /* 0x80 */
} Self;

/* structs de um campo: o original trata as escritas como possiveis apelidos das leituras da imagem */
extern struct { f32 v; } D_003FAE08;
extern struct { f32 v; } D_003FAE0C;
extern struct { s32 v; } D_003FAE10;
extern struct { s32 v; } D_003FAE14;
extern s16 D_005B6BD0[][216];
extern void lib_memcpy(void *dst, const void *src, s32 n);

void FUN_00177648(Self *self)
{
    Image *img;
    u8 *src;
    s32 i;

    if (self->enabled == 0 || (img = self->image) == 0) {
        D_003FAE10.v = 0;
        D_003FAE14.v = 0;
        return;
    }
    if (self->frozen == 0) {
        D_003FAE10.v = img->w;
        D_003FAE14.v = img->h;
        D_003FAE08.v = img->x;
        D_003FAE0C.v = img->y;
        src = (u8 *)self->image + 8;
        for (i = 0; i < D_003FAE14.v; i++) {
            lib_memcpy(D_005B6BD0[i], src, img->w * 2);
            src += img->w * 2;
        }
    }
}
