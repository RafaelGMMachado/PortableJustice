/* Prepara o gerente de carga: lê o relógio/estado do IOP, procura o arquivo do disco e reserva o
   buffer do CD alinhado em 2048. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;

typedef struct { s32 lsn; u32 size; char name[16]; u8 date[8]; u32 flag; } CdFile;   /* sceCdlFILE */

asm(".extern D_003F7BB8, 4");
asm(".extern D_003F7BBC, 4");
extern s32 D_003F7BB8, D_003F7BBC;
extern struct { u8 trycount, spindlctrl, datapattern, pad; } D_003FADF8;
extern char D_003D03D0[], D_003D03E0[];
extern u8 D_005AE470[];

extern s32 FUN_0034c900(s32 *, s32 *);
extern s32 FUN_0034bdc0(CdFile *, const char *);
extern s32 debug_print(s32, const char *, ...);
extern void FUN_00175f40(void *, s32 lsn, u32 sectors);
extern s32 sceSifAllocIopHeap(s32);
extern s32 FUN_0034cab0(s32, s32, s32);
extern void FUN_00174f80(s32);

void disc_init(void)
{
    CdFile file;

    D_003FADF8.trycount = 0xC8;
    D_003FADF8.spindlctrl = 0;
    D_003FADF8.datapattern = 0;
    FUN_0034c900(&D_003F7BB8, &D_003F7BBC);
    if (D_003F7BB8 != 0)
        D_003FADF8.spindlctrl = 0;
    if (FUN_0034bdc0(&file, D_003D03D0) != 0) {
        debug_print(2, D_003D03E0);
        FUN_00175f40(D_005AE470, file.lsn, (file.size + 0x7FF) >> 11);
    }
    FUN_0034cab0(0x28, 3, (sceSifAllocIopHeap(0x14800) + 0x7FF) & ~0x7FF);
    FUN_00174f80(0);
}
