#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7BC0, 1");
asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD0, 4");
asm(".extern D_003F7BD4, 4");
asm(".extern D_003F7BD8, 1");
extern s8 D_003F7BC0;
extern s8 D_003F7BC1;
extern s8 D_003F7BD8;
extern s32 D_003F7BD0;
extern s32 D_003F7BD4;
extern s8 *D_003FADFC;
extern const char D_003F7BE0[];
extern void debug_print(s32 type, const char *msg, ...);
extern void sceCdStResume(void);
extern void FUN_00118290(s32 a, s32 b);

/* Agenda a leitura em fluxo de `size` bytes para `buf`. Nomes sao hipoteses. */
void disc_stream_read_async(s32 buf, s8 *done, s32 size)
{
    if (D_003F7BD8) {
        debug_print(2, D_003F7BE0);
        sceCdStResume();
        D_003F7BD8 = 0;
        D_003F7BC1 = 1;
    }
    if (!D_003F7BC1)
        FUN_00118290(1, 0);
    D_003FADFC = done;
    *done = 0;
    D_003F7BD0 = buf;
    D_003F7BD4 = size;
    D_003F7BC0 = 1;
}
