#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD0, 4");
asm(".extern D_003F7BD4, 4");
extern s8 D_003F7BC1;
extern s32 D_003F7BD0;
extern s32 D_003F7BD4;
extern s8 D_003F7EC8[];
extern char D_003FADF8[4];
extern const char D_003D0400[];
extern const char D_003D0410[];
extern s32 disc_find_file(const char *name, s32 *lba, s32 *size, s32 a3);
extern void FUN_00350a48(const char *msg, ...);
extern void debug_print(s32 type, const char *msg, ...);
extern void FUN_00148cc0(s32 color);
extern void FUN_00148cc8(void);
extern void FUN_00147710(void);
extern s32 FUN_0034cae0(s32 lba, char *status);

/* Posiciona a leitura em fluxo no arquivo `name`, `off` bytes adiante. */
void disc_stream_seek(const char *name, s32 off)
{
    s32 lba, size;

    D_003F7BD0 = 0;
    D_003F7BD4 = 0;
    if (!disc_find_file(name, &lba, &size, 0)) {
        FUN_00350a48(D_003D0400, name);
        return;
    }
    debug_print(0x400000, D_003D0410, name, off, lba, size);
    D_003F7BC1 = 1;
    FUN_00148cc0(0xFFFFFF);
    while (FUN_0034cae0(lba + (off >> 11), D_003FADF8) == 0) {
        FUN_00147710();
        if (D_003F7EC8[0] != 0)
            for (;;);
    }
    FUN_00148cc8();
}
