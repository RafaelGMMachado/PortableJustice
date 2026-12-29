/* expand (Small/Pawn, amx.c): descompacta o codigo gravado em base 128, de tras para a frente, com
   uma janela de 64 posicoes pendentes para nao sobrescrever o que ainda nao foi lido. */
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef unsigned char u8; typedef signed char s8;
typedef int s64 __attribute__((mode(DI)));

typedef struct { s64 memloc; u32 c; } Spare;

void FUN_00322f70(u8 *code, s32 codesize, s32 memsize)
{
    u32 c;
    Spare spare[64];
    s32 sh = 0, st = 0, sc = 0;
    s32 shift;
    s64 size = codesize;
    s64 mem = memsize;

    while (size > 0) {
        c = 0;
        shift = 0;
        do {
            size--;
            c |= (u32)(code[(s32)size] & 0x7f) << shift;
            shift += 7;
        } while (size > 0 && (code[(s32)size - 1] & 0x80) != 0);
        if ((code[(s32)size] & 0x40) != 0) {
            while (shift < 8 * sizeof(u32)) {
                c |= (u32)0xff << shift;
                shift += 8;
            }
        }
        while (sc && spare[sh].memloc > size) {
            *(u32 *)(code + (s32)spare[sh].memloc) = spare[sh].c;
            sh = (sh + 1) % 64;
            sc--;
        }
        mem -= sizeof(u32);
        if (mem > size || (mem == size && mem == 0)) {
            *(u32 *)(code + (s32)mem) = c;
        } else {
            spare[st].memloc = mem;
            spare[st].c = c;
            st = (st + 1) % 64;
            sc++;
        }
    }
}
