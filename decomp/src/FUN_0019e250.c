/* Converte um caractere ASCII no codigo Shift-JIS de largura inteira (0 se nao houver). Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { u16 code; u16 ascii; } SjisPair;

extern SjisPair D_003A5A88[];   /* simbolos, um a um */
extern SjisPair D_003A5B10[];   /* faixas: digitos, maiusculas, minusculas */

static inline u16 symbol(s32 c, s32 first) { return D_003A5A88[c - first].code; }

u16 FUN_0019e250(u8 c)
{
    s32 sym = 0;
    s32 range = 0;
    u16 code = 0;

    if (c >= 0x20 && c <= 0x2F) {
        sym = 1;
    } else if (c >= 0x30 && c <= 0x39) {
        range = 0;
    } else if (c >= 0x3A && c <= 0x40) {
        sym = 0xB;
    } else if (c >= 0x41 && c <= 0x5A) {
        range = 1;
    } else if (c >= 0x5B && c <= 0x60) {
        sym = 0x25;
    } else if (c >= 0x61 && c <= 0x7A) {
        range = 2;
    } else if (c >= 0x7B && c <= 0x7E) {
        sym = 0x3F;
    } else {
        return 0;
    }
    if (sym)
        code = symbol(c, sym + 0x1F);
    else
        code = D_003A5B10[range].code + c - D_003A5B10[range].ascii;
    return code;
}
