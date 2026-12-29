/* FUN_002a0c28 (WMLeaderStateDeath): indice do lider com o nome dado, ou -1. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct Ent { char pad[0x70]; char *name; } Ent;

extern s32 D_003F98E0;
asm(".extern D_003F98E0, 4");
extern void *D_006CA758[];
extern Ent *handle_target(void **h);
extern s32 lib_strcasecmp(char *a, char *b);

static inline Ent *hget(void **h) {
    if (!*h) return 0;
    return handle_target(h);
}

s32 FUN_002a0c28(char *name) {
    s32 i;
    s32 found = -1;

    for (i = 0; i < D_003F98E0; i++) {
        if (lib_strcasecmp(name, hget(&D_006CA758[i])->name) == 0) {
            found = i;
            break;
        }
    }
    return found;
}
