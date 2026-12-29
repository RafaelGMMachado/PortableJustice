/* Espera a leitura pendente (tipo 1 ou 2) terminar; trava de proposito se houver erro. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 state; s32 a; s32 b; s32 c; } Request;

extern Request D_005B6178;
extern s8 D_003F7EC8[];
extern char D_003FADF8[4];

extern void FUN_00148cc0(s32 color);
extern void FUN_00148cc8(void);
extern void FUN_00147710(void);
extern s32 sceCdReadIOPMem(s32 a, s32 b, s32 c, char *status);
extern s32 sceCdRead(s32 a, s32 b, s32 c, char *status);

void FUN_00175df0(void)
{
    switch (D_005B6178.state) {
    case 2:
        FUN_00148cc0(0xFFFFFF);
        while (sceCdReadIOPMem(D_005B6178.a, D_005B6178.b, D_005B6178.c, D_003FADF8) == 0) {
            FUN_00147710();
            if (D_003F7EC8[0] != 0)
                for (;;);
        }
        FUN_00148cc8();
        break;
    case 1:
        FUN_00148cc0(0xFFFFFF);
        while (sceCdRead(D_005B6178.a, D_005B6178.b, D_005B6178.c, D_003FADF8) == 0) {
            FUN_00147710();
            if (D_003F7EC8[0] != 0)
                for (;;);
        }
        FUN_00148cc8();
        break;
    }
}
