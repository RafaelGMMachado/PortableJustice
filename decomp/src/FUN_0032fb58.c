#include "../include/function_names.h"
#include "../include/common.h"

/* Atualização por quadro de um estado global (hipótese: menu/sequência em andamento). */
asm(".extern D_003FA164, 4");
asm(".extern D_003FA170, 4");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA1B4, 4");
asm(".extern D_003FA1B8, 4");

struct E__FUN_0032fb58 {
    char pad0[0x10];
    s32 f10;
};

extern void *D_003FA164;
extern s32 D_003FA170;
extern s32 D_003FA174;
extern s32 D_003FA1AC;
extern s32 D_003FA1B4;
extern s32 D_003FA1B8;
extern s8 D_003FA818;
extern char D_004C2200[];

extern s32 FUN_0014feb8(void);
extern void FUN_0014fe68(void);
extern struct E__FUN_0032fb58 *pad_input(s32);
extern void FUN_00330de8(void);
extern void FUN_0032fe50(s32);
extern void FUN_003301d8(s32);
extern void FUN_001a5ff8(s32);
extern s32 FUN_0031c6a0(void);
extern void FUN_0032f280(void *);
extern void FUN_001188c8(void *);

void task_flashPlayerRun(void)
{
    if (D_003FA164 == 0)
        return;
    if (FUN_0014feb8()) {
        if (pad_input(D_003FA174)->f10 & 0x800)
            FUN_0014fe68();
        return;
    }
    FUN_00330de8();
    if (D_003FA1AC != 0) {
        if ((u8)D_003FA818 < 2) {
            FUN_0032fe50(D_003FA1B8);
            D_003FA1B8 = -1;
            return;
        } else if (D_003FA818 == 2) {
            FUN_003301d8(D_003FA1B8);
            D_003FA1B8 = -1;
            return;
        }
        FUN_001a5ff8(0);
        D_003FA1AC = 0;
    } else {
        if (D_003FA818 == 0 && D_003FA174 == -1 && (pad_input(0)->f10 & 0x840))
            D_003FA174 = 0;
    }
    D_003FA170 = FUN_0031c6a0();
    FUN_0032f280(D_003FA164);
    if (D_003FA1B4 != 0)
        FUN_001188c8(D_004C2200);
}
