/* Conta e registra as animações de cada efeito, em duas passadas. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8360, 4");
asm(".extern D_003F8364, 4");

typedef struct Fx {
    char *name;     /* 0x00 */
    u8 count[3];    /* 0x04 */
    u16 first[3];   /* 0x08 */
} Fx;               /* 0x10 */

extern Fx D_003A6460[22];
extern char *D_003A65C0[];
extern void **D_003F8360;
extern s32 D_003F8364;
extern char D_003D5530[];
extern char D_003D5468[];
extern char D_003D5550[];
extern char D_003D5588[];
extern char D_003D55D0[];
extern char D_003F8448[];

extern void debug_print(s32, const char *, ...);
extern s32 lib_sprintf(char *, const char *, ...);
extern void *FUN_00176b68(char *);
extern void *lump_find_entry(void *, char *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017b478(s32, const char *);

void FUN_001ae518(void)
{
    char name[0x40];
    char file[0x80];
    s32 pass;
    s32 i, j, k, n;
    void *r;

    debug_print(8, D_003D5530);
    pass = 0;
again:
    {
        for (i = 0; i < 22; i++) {
            file[0] = 0;
            for (j = 0; j < 3; j++) {
                D_003A6460[i].count[j] = 0;
                if (file[0] == 0) {
                    lib_sprintf(name, D_003D5468, D_003A6460[i].name, j, 0);
                    for (k = 0; D_003A65C0[k] != 0; k++) {
                        lib_sprintf(file, D_003F8448, D_003A65C0[k]);
                        if (lump_find_entry(FUN_00176b68(file), name, 0)) {
                            if (!pass)
                                debug_print(8, D_003D5550, D_003A6460[i].name, j, file);
                            break;
                        }
                    }
                    if (D_003A65C0[k] == 0) {
                        if (!pass)
                            debug_print(8, D_003D5588, D_003A6460[i].name, j);
                        file[0] = 0;
                        continue;
                    }
                }
                for (n = 0;; n++) {
                    lib_sprintf(name, D_003D5468, D_003A6460[i].name, j, n);
                    r = lump_get_entry(file, name, 0);
                    if (r == 0)
                        break;
                    if (pass == 1) {
                        if (n == 0)
                            D_003A6460[i].first[j] = D_003F8364;
                        D_003F8360[D_003F8364] = r;
                    }
                    D_003F8364++;
                    D_003A6460[i].count[j]++;
                }
            }
        }
        if (!pass) {
            pass = 1;
            D_003F8360 = FUN_0017b478(D_003F8364 * (s32)sizeof(void *), D_003D55D0);
            D_003F8364 = 0;
            goto again;
        }
    }
}
