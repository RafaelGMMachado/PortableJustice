/* FUN_00173350: cor inicial do vertice a partir da configuracao global. Nomes sao hipoteses. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Rgb { u8 c[3]; } Rgb;
typedef struct Out { Rgb pad0[3]; s8 u; s8 v; s8 w; } Out;

extern V3 D_00576068;

void FUN_00173350(V3 *pos, Out *out) {
    V3 p = *pos;
    V3 unused; /* vaga de 16 bytes sem uso no quadro original (sp+0x10) */
    s32 i;
    u8 *c;

    for (i = 2, c = &out->pad0[2].c[2]; i >= 0; i--) {
        *c = 0;
        c -= sizeof(Rgb);
    }
    out->u = (s32)(D_00576068.x * 127.0f);
    out->v = (s32)(D_00576068.y * 127.0f);
    out->w = 0x18;
}
