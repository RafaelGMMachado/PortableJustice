#include "../include/function_names.h"
#include "../include/common.h"

extern s32 D_003AD630;       /* caracteres no buffer */
extern char D_006E0F80[128]; /* buffer da linha */

void lib_kputs(const char *s);

/* putchar com buffer de linha: descarrega em '\n' ou quando enche */
void FUN_0034f940(s32 c) {
    if (D_003AD630 >= 126) {
        D_003AD630 = 0;
        D_006E0F80[127] = 0;
        lib_kputs(D_006E0F80);
    }
    if (c == '\n') {
        D_006E0F80[D_003AD630++] = c;
        D_006E0F80[D_003AD630] = 0;
        D_003AD630 = 0;
        lib_kputs(D_006E0F80);
    } else {
        D_006E0F80[D_003AD630++] = c;
    }
}
