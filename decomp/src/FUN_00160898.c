#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Row { s32 kind; char p[0xB4]; } Row;

extern char D_003CDED0[];
extern s32 D_003F85F8;
extern Row D_006C2D60[];

extern s32 lib_strncmp(char *a, char *b, s32 n);
extern void lib_memset(void *p, s32 v, s32 n);
extern s32 lib_strcmp(char *a, char *b);

s32 FUN_00160898(char *name)
{
    char buf[3];
    char *p;
    s32 i;

    if (lib_strncmp(name, D_003CDED0, 10) == 0) {
        p = name + 10;
        for (i = 0; i < D_003F85F8; i++) {
            s32 k;

            lib_memset(buf, 0, 3);
            k = D_006C2D60[i].kind;
            if (k < 10) {
                buf[0] = k + '0';
            } else {
                buf[0] = k / 10 + '0';
                buf[1] = k % 10 + '0';
            }
            if (lib_strcmp(p, buf) == 0)
                return 1;
        }
        return 0;
    }
    return 1;
}
