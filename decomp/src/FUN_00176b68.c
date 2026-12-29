#include "../include/function_names.h"
asm(".extern D_003F7B28, 4");
typedef struct { char name[0x10]; char *path; int flags; char pad[0x10]; } E;
extern int D_003F7B28;
extern E D_005ADA50[];
extern int lib_strcmp(void *, char *);

char *FUN_00176b68(char *name)
{
    int i;
    for (i = 0; i < D_003F7B28; i++) {
        if (lib_strcmp(D_005ADA50[i].name, name) == 0 && ((D_005ADA50[i].flags ^ 1) & 1)) {
            break;
        }
    }
    if (i < D_003F7B28) {
        return D_005ADA50[i].path;
    }
    return 0;
}
