/* Guarda quatro valores num registro circular de 64 entradas; quando o cursor alcanca o limite, avisa e
   lista tudo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Rec { s32 a, b, c, d; } Rec;

extern Rec D_005CDFB0[64];
extern s32 D_003FAECC, D_003FAEC8;
extern char D_003D0AC8[], D_003D0B08[];
extern void debug_print(s32, const char *, ...);

void card_log(s32 a, s32 b, s32 c, s32 d)
{
    D_005CDFB0[D_003FAECC].a = a;
    D_005CDFB0[D_003FAECC].b = b;
    D_005CDFB0[D_003FAECC].c = c;
    D_005CDFB0[D_003FAECC].d = d;
    D_003FAECC++;
    if (D_003FAECC == 64)
        D_003FAECC = 0;
    if (D_003FAECC == D_003FAEC8) {
        s32 i;

        debug_print(0x8000, D_003D0AC8);
        for (i = 0; i < 64; i++)
            debug_print(0x8000, D_003D0B08, i, D_005CDFB0[i].a, D_005CDFB0[i].b, D_005CDFB0[i].c, D_005CDFB0[i].d);
    }
}
