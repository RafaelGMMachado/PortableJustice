#include "../include/function_names.h"
asm(".extern D_003F7B28, 4");
typedef struct { char name[0x10]; char *path; int flags; char pad[0x10]; } E;
extern int D_003F7B28;
extern char D_003D0600[];
extern E D_005ADA50[];
int lib_strcmp(void *, char *);
char *lump_get(char *);
void *lump_find_entry(char *, char *, int);
void debug_print(int, char *, char *);
void *lump_get_entry(char *name, char *sub, int warn)
{
    char *file = 0;
    int i;
    void *res;

    for (i = 0; i < D_003F7B28; i++) {
        if (lib_strcmp(D_005ADA50[i].name, name) == 0) {
            if (D_005ADA50[i].flags & 1) {
                if (lib_strcmp(D_005ADA50[i].path, sub) == 0) return D_005ADA50[i].path + 0x100;
            } else {
                file = D_005ADA50[i].path;
                break;
            }
        }
    }
    if (!file) {
        file = lump_get(name);
        if (!file) return 0;
    }
    res = lump_find_entry(file, sub, warn);
    if (res) return *(void **)((char *)res + 4);
    if (warn) debug_print(2, D_003D0600, name);
    return 0;
}
