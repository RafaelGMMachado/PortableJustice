/* Fila de comandos do cartão de memória (libmc): espera o comando pendente, entrega o resultado e dispara o
   próximo. Devolve 1 enquanto há trabalho. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 op; s32 a; s32 b; s32 c; } McCmd;   /* os parâmetros mudam com o comando */

extern s32 D_003FAEB4, D_003FAEB8, D_003FAEBC, D_003FAEC0, D_003FAEC8, D_003FAED0, D_003FAED4, D_003FAED8, D_003FAEDC;
extern McCmd D_005CDB40;
extern McCmd D_005CDFB0[];
extern u8 D_005CDB80[];
extern char D_003F7C88[], D_003D0930[], D_003D0940[], D_003D0950[], D_003D0968[], D_003D0978[], D_003D0988[],
    D_003D0998[], D_003D09A8[], D_003D09C0[], D_003D09D0[], D_003D09E8[], D_003D09F8[], D_003D0A08[], D_003D0A18[],
    D_003D0A38[], D_003D0A68[];

extern s32 debug_print(s32, const char *, ...);
extern s32 FUN_0017b218(void);
extern void FUN_0017aac0(McCmd *, s32 *);
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 FUN_0034d138(s32, s32, s32, s32);
extern s32 FUN_0034d260(s32, s32, s32);
extern s32 FUN_0034d298(s32);
extern s32 FUN_0034d358(s32, s32, s32);
extern s32 FUN_0034d4e8(s32, s32, s32);
extern s32 FUN_0034d600(s32, s32, s32);
extern s32 FUN_0034d898(s32, s32, s32 *, s32, s32);
extern s32 FUN_0034da18(s32, s32, s32, s32, s32, void *);
extern s32 FUN_0034dbf8(s32, s32, s32, s32);
extern s32 FUN_0034dd38(s32, s32);
extern s32 FUN_0034de08(s32, s32, s32);
extern s32 FUN_0034df38(s32, s32);

s32 card_update(s32 *out)
{
    s32 busy, r, more;

    busy = sceMcSync(1, 0, &D_003FAEB4) == 0;
    if (!busy && D_003FAED0) {
        FUN_0017aac0(&D_005CDB40, out);
        D_003FAED0 = 0;
    }
    if (!FUN_0017b218() && !busy) {
        D_003FAED0 = 1;
        D_005CDB40 = D_005CDFB0[D_003FAEC8];
        busy = 1;
        r = 0;
        switch (D_005CDB40.op) {
        case 0:
            debug_print(0x8000, D_003D0930, D_005CDB40.a);
            D_003FAEC0 = 1;
            r = D_003FAEDC = FUN_0034d138(D_003FAEB8, D_003FAEBC, D_005CDB40.a, D_005CDB40.b);
            break;
        case 1:
            debug_print(0x8000, D_003F7C88);
            D_003FAEC0 = 0;
            r = FUN_0034d298(D_003FAEDC);
            break;
        case 5:
            if (D_005CDB40.a) {
                debug_print(0x8000, D_003D0940, D_005CDB40.a, D_005CDB40.b);
                r = FUN_0034d600(D_003FAEDC, D_005CDB40.a, D_005CDB40.b);
            }
            break;
        case 3:
        case 4:
            if (D_005CDB40.op == 4)
                debug_print(0x8000, D_003D0950, D_005CDB40.a, D_005CDB40.b);
            else
                debug_print(0x8000, D_003D0968, D_005CDB40.a, D_005CDB40.b);
            r = FUN_0034d4e8(D_003FAEDC, D_005CDB40.a, D_005CDB40.b);
            break;
        case 2:
            debug_print(0x8000, D_003D0978, D_005CDB40.a, D_005CDB40.b);
            r = FUN_0034d358(D_003FAEDC, D_005CDB40.a, D_005CDB40.b);
            break;
        case 6:
            debug_print(0x8000, D_003D0988, D_005CDB40.a);
            r = FUN_0034da18(D_003FAEB8, D_003FAEBC, D_005CDB40.a, 0, 0x10, D_005CDB80);
            break;
        case 7:
            r = FUN_0034de08(D_003FAEB8, D_003FAEBC, D_005CDB40.a);
            debug_print(0x8000, D_003D0998, D_005CDB40.a);
            break;
        case 8:
            debug_print(0x8000, D_003D09A8, D_005CDB40.a, D_005CDB40.b);
            r = FUN_0034d898(D_005CDB40.a, D_005CDB40.b, &D_003FAED8, D_005CDB40.c, 0);
            break;
        case 9:
            debug_print(0x8000, D_003D09C0, D_005CDB40.a, D_005CDB40.b);
            r = FUN_0034dd38(D_005CDB40.a, D_005CDB40.b);
            break;
        case 10:
            debug_print(0x8000, D_003D09D0, D_005CDB40.a, D_005CDB40.b);
            r = FUN_0034df38(D_005CDB40.a, D_005CDB40.b);
            break;
        case 11:
            debug_print(0x8000, D_003D09E8, D_005CDB40.a);
            r = FUN_0034dbf8(D_003FAEB8, D_003FAEBC, D_005CDB40.a, 0);
            break;
        case 12:
            debug_print(0x8000, D_003D09F8, D_005CDB40.a);
            r = FUN_0034d260(D_003FAEB8, D_003FAEBC, D_005CDB40.a);
            break;
        case 13:
            debug_print(0x8000, D_003D0A08, D_005CDB40.a);
            break;
        default:
            debug_print(0x8000, D_003D0A18);
            break;
        }
        if (r > 0)
            debug_print(0x8000, D_003D0A38);
        else if (r < 0)
            debug_print(0x8000, D_003D0A68, r);
        if (D_003FAED4 == -1) {
            if (++D_003FAEC8 == 0x40)
                D_003FAEC8 = 0;
        }
    }
    more = 0;
    if (!FUN_0017b218() || busy)
        more = 1;
    return more;
}
