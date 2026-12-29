#include "../include/common.h"

typedef struct { char pad0[0x4F8]; s32 state; } Boss;

extern void FUN_00313938(char *o, s32 n);
extern void *FUN_00296300(void);
extern s32 FUN_00296c18(void *mgr);
extern void FUN_00296c28(void *mgr);
extern Boss *D_003F9A94;
extern char *D_003F9AA8;

static inline s32 boss_ready(Boss *b) { return b->state != 1; }

/* Comando de script: evento de fase args[1] (nomes sao hipoteses). */
s32 FUN_00263110(void *ctx, s32 *args) {
    switch (args[1]) {
    case 2:
        FUN_00313938(D_003F9AA8, -1);
        break;
    case 3:
        FUN_00313938(D_003F9AA8, 0);
        break;
    case 4:
        FUN_00313938(D_003F9AA8, 1);
        break;
    case 5:
        FUN_00313938(D_003F9AA8, 2);
        break;
    case 6:
        if (boss_ready(D_003F9A94)) return 1;
        break;
    case 7:
        if (FUN_00296c18(FUN_00296300())) return 1;
        break;
    case 8:
        FUN_00296c28(FUN_00296300());
        break;
    }
    return 0;
}
