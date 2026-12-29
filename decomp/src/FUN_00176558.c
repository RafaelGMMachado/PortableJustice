#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7BC0, 1");
typedef struct Request { s32 state; s32 lba; s32 sectors; void *buf; } Request;
extern s8 D_003F7BC0;
extern s8 *D_003FADFC;
extern Request D_005B6178;
extern const char D_003D0400[];
extern s32 disc_find_file(const char *name, s32 *lba, s32 *size, s32 a3);
extern void FUN_00350a48(const char *msg, ...);
extern void FUN_00175df0(void);

/* Agenda a leitura de `size` bytes (0 = o arquivo todo) de `name`, a partir de `off`. */
void disc_read_async(const char *name, void *buf, s8 *done, s32 size, s32 off)
{
    s32 lba, total;

    if (!disc_find_file(name, &lba, &total, 0)) {
        FUN_00350a48(D_003D0400, name);
        *(s32 *)0 = 0;
        return;
    }
    if (size == 0)
        size = total;
    D_003FADFC = done;
    *done = 0;
    D_005B6178.state = 2;
    D_005B6178.lba = lba + (off >> 11);
    D_005B6178.sectors = (size + 0x7FF) >> 11;
    D_005B6178.buf = buf;
    FUN_00175df0();
    D_003F7BC0 = 1;
}
