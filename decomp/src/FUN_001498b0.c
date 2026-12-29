#include "../include/function_names.h"
#include "../include/common.h"

/* Carrega os pacotes da fase atual, do ultimo para o primeiro. Nomes sao hipoteses. */
asm(".extern D_003F738D, 1");

typedef struct Level {
    s32 id;
    u8 pad4[0xB4];
} Level;

extern s8 D_003F738D;
extern Level D_006C2D60[];
extern char *D_003A9C20[][6];
extern char D_003F73A8[];
extern char D_003F73B0[];

extern void FUN_00148d78(s32);
extern void FUN_001a30b0(s32);
extern void FUN_00148dd0(s32);
extern char *FUN_001bf978(char *, s32, s32, s32);
extern char *lib_strstr(const char *, const char *);
extern s32 FUN_00176b68(char *);
extern void FUN_00175a90(s32);

static inline char *pack(s32 i)
{
    return D_003A9C20[D_006C2D60[D_003F738D].id][i];
}

void FUN_001498b0(s32 arg)
{
    s32 i = 0;
    s32 n;

    FUN_00148d78(1);
    FUN_001a30b0(1);
    FUN_00148dd0(arg);
    for (n = 0; pack(i) != 0; n++)
        i++;
    for (i = n - 1; i >= 0; i--) {
        char *s = pack(i);
        char *r;

        if (i == 0)
            r = FUN_001bf978(s, D_006C2D60[D_003F738D].id, 0, 0);
        else if (lib_strstr(s, D_003F73A8))
            r = FUN_001bf978(s, D_006C2D60[D_003F738D].id, 1, 0);
        else if (lib_strstr(s, D_003F73B0))
            r = FUN_001bf978(s, D_006C2D60[D_003F738D].id, 2, 0);
        else
            r = s;
        FUN_00175a90(FUN_00176b68(r));
    }
    FUN_001a30b0(0);
    FUN_00148d78(0);
}
