/* Prepara os dois nucleos do SPU2: volumes mestres, entradas e retornos de efeito. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern f32 D_003FB09C;
extern char D_003D32F8[];
extern s32 sceSdRemote(s32, s32, ...);
extern void debug_print(s32, const char *, ...);

void sound_init_spu(void)
{
    s32 i;

    if (sceSdRemote(1, 0x8000, 0) == -1)
        debug_print(8, D_003D32F8);
    sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    sceSdRemote(1, 0x8010, 0x981, (s32)(D_003FB09C * 16383.0f));
    sceSdRemote(1, 0x8010, 0xA81, (s32)(D_003FB09C * 16383.0f));
    for (i = 0; i < 2; i++) {
        sceSdRemote(1, 0x8010, i | 0xB80, 0);
        sceSdRemote(1, 0x8010, i | 0xC80, 0);
        sceSdRemote(1, 0x8010, i | 0xF80, 0);
        sceSdRemote(1, 0x8010, i | 0x1080, 0);
        if (i == 1) {
            sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
            sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
        }
        sceSdRemote(1, 0x8030, i | 0x1300, 0);
        sceSdRemote(1, 0x8030, i | 0x1400, 0);
    }
    sceSdRemote(1, 0x8010, 0x800, 0xC00);
    sceSdRemote(1, 0x8010, 0x801, 0xC0C);
}
