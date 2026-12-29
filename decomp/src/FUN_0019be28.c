#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry {
    char name[0x10];
    s8 used;
    u8 pad11[5];
    s8 done;
    u8 pad17[0x1D];
} Entry;

extern Entry D_006D05A0[];
extern char D_003F7EF8[];
extern s32 D_003FB004;
extern s32 FUN_0019a030(void);
extern s32 lib_strstr(const char *, const char *);

s32 FUN_0019be28(void) {
    s32 i;
    s32 k;
    Entry *tab;

    for (i = 0; i < 6; i++) {
        tab = D_006D05A0;
        k = FUN_0019a030();
        if (!tab[k].used && lib_strstr(tab[FUN_0019a030()].name, D_003F7EF8) == 0 && tab[i].done) {
            D_003FB004 = 1;
            return 1;
        }
    }
    return D_003FB004;
}
