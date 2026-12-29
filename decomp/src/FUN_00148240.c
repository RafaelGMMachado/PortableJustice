#include "../include/function_names.h"
typedef int s32;

typedef struct Entry {
    s32 key;
    s32 prio;
    const char *name;
    s32 value;
} Entry;

asm(".extern D_003F7338, 4");
asm(".extern D_003F733C, 4");
extern s32 D_003F7338;
extern s32 D_003F733C;
extern Entry D_00561580[];
extern void FUN_001484b0(void);

void task_add(s32 key, s32 prio, const char *name, s32 value) {
    s32 i;

    for (i = 0; i < D_003F7338; i++) {
        if (D_00561580[i].key == key) {
            return;
        }
    }
    for (i = D_003F7338; i > 0 && prio < D_00561580[i - 1].prio; i--) {
        D_00561580[i] = *(D_00561580 + i - 1);
    }
    D_00561580[i].key = key;
    D_00561580[i].prio = prio;
    D_00561580[i].name = name;
    D_00561580[i].value = value;
    if (D_003F733C >= i) {
        D_003F733C++;
    }
    D_003F7338++;
    FUN_001484b0();
}
