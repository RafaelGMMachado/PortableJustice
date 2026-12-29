#include "../include/function_names.h"
#include "../include/common.h"

/* Carrega em sequencia os pacotes listados no indice do arquivo (2048 B de cabecalho). Nomes sao hipoteses. */
asm(".extern D_003F7B28, 4");
asm(".extern D_003F7B2C, 4");

typedef struct Pack {
    char name[0x10];
    void *data;
    s32 flags;
    s32 size;
    s32 used;
    s32 unk20;
    s32 loaded;
} Pack;

typedef struct Item {
    char name[0x24];
    s32 size;
} Item;

extern s32 D_003F7B28;
extern s32 D_003F7B2C;
extern char D_003D0618[];
extern char D_003D0630[];
extern char D_003D0648[];
extern char D_003F7C08[];
extern Item D_005B6200[];
extern Pack D_005ADA50[];

extern void debug_print(s32, const char *, ...);
extern void FUN_00176720(s32, void *, s32, s32);
extern void FlushCache(s32);
extern s32 *FUN_00174f88(s32, const char *);
extern s32 FUN_001a2eb8(void);
extern void FUN_00176cf8(const char *);
extern s32 FUN_00175520(void *);
extern void FUN_00174ff0(void *, s32);
extern char *lib_strcpy(char *, const char *);

void FUN_001770e0(s32 file)
{
    s32 off;
    s32 i;

    debug_print(2, D_003D0618, file);
    off = 0x800;
    i = 0;
    debug_print(2, D_003D0630);
    FUN_00176720(file, D_005B6200, 0x800, 0);
    debug_print(2, D_003F7C08);
    FlushCache(0);
    while (D_005B6200[i].name[0] != 0) {
        char *name = D_005B6200[i].name;
        s32 size;
        s32 round;
        s32 t;
        s32 rest;
        s32 *p;

        debug_print(2, D_003D0648, name);
        size = D_005B6200[i].size;
        round = (size + 0x7FF) & ~0x7FF;
        p = FUN_00174f88(round | 0x100, D_005ADA50[D_003F7B28].name);
        if (p == 0)
            *p = 0;
        FUN_00176720(file, p, round, off);
        i++;
        t = FUN_001a2eb8();
        off += round;
        FUN_00176cf8(name);
        rest = FUN_00175520(p) - 0x100;
        D_003F7B2C = 0;
        rest = size - rest;
        FUN_00174ff0(p, rest);
        D_005ADA50[D_003F7B28].size = rest;
        t -= FUN_001a2eb8();
        D_005ADA50[D_003F7B28].used = t;
        D_005ADA50[D_003F7B28].unk20 = 0;
        D_005ADA50[D_003F7B28].flags = 0;
        lib_strcpy(D_005ADA50[D_003F7B28].name, name);
        D_005ADA50[D_003F7B28].data = p;
        D_005ADA50[D_003F7B28].loaded = 1;
        D_003F7B28++;
    }
}
