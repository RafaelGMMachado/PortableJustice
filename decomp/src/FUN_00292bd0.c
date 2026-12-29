/* FUN_00292bd0 (PlasmaBoltEffect): duas explosoes de particulas em pos, com tamanho 1.5 * nivel (ate 5). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char p0[0x14]; s32 level; char light[4]; } Obj;

extern char D_004D5838[];
extern char D_006C9E68[];
extern char D_006C9EC0[];
extern void FUN_001552e0(V3 *, f32, s32, s32, void *, void *);
extern void FUN_00173278(void *);

static inline f32 fmin(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

void PlasmaBoltEffect_v5(Obj *self, V3 *pos) {
    V3 t;
    f32 size;

    size = fmin(self->level * 1.5f, 5.0f);
    t = *pos;
    FUN_001552e0(&t, size, 15, 20, D_006C9E68, D_004D5838);
    t = *pos;
    FUN_001552e0(&t, size, 15, 20, D_006C9EC0, D_004D5838);
    FUN_00173278(self->light);
}
