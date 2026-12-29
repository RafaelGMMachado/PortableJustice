/* FUN_001727f8: guarda a cor e a direcao (z invertido) da luz 1, em espaco de camera. Nomes sao hipoteses. */
typedef unsigned short u16; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Color { u16 r, g, b, a; } Color;

extern Color D_003FADC8;
asm(".extern D_003FADC8, 16");
extern V3 D_005760E8;
extern f32 D_006BC800[];
extern void FUN_001427d0(V3 *out, f32 *m, V3 *v);

void FUN_001727f8(V3 *dir, Color *color) {
    V3 d = *dir;

    D_003FADC8.r = color->r;
    D_003FADC8.g = color->g;
    D_003FADC8.b = color->b;
    D_003FADC8.a = color->a;
    FUN_001427d0(&D_005760E8, D_006BC800, &d);
    D_005760E8.z = -D_005760E8.z;
}
