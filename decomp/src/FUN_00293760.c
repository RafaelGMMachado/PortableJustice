/* FUN_00293760 (MaceThrowEffect): explosao e som em pos; se quase parado, desliga o som do arremesso. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } T12;
typedef struct Obj { char p0[0x14]; s32 snd; f32 speed; } Obj;
extern char D_003E4828[];
extern char D_003E4838[];
extern char D_006CA020[];
extern char D_006CA078[];

void FUN_00155c80(T12 *, f32, s32, void *, void *, s32);
void *lump_get_entry(void *, void *, s32);
void FUN_001a4640(void *, T12 *, f32);
void FUN_001a4038(s32);

void MaceThrowEffect_v5(Obj *self, T12 *pos) {
    T12 t;
    void *h;

    t = *pos;
    FUN_00155c80(&t, 8.0f, 0, D_006CA078, D_006CA020, 0);
    h = lump_get_entry(D_003E4828, D_003E4838, 1);
    t = *pos;
    FUN_001a4640(h, &t, 1.0f);
    if (self->speed < 0.1f)
        FUN_001a4038(self->snd);
}
