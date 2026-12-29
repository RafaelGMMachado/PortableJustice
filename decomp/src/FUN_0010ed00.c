#include "../include/function_names.h"
#include "../include/common.h"

/* Dados da próxima fase: célula do mapa, nome, até três objetivos e os personagens vetados. */
typedef struct Goal { char name[16]; } Goal;

extern void *lib_memset(void *, s32, u32);
extern char *lib_strcpy(char *, const char *);
extern char *lib_strchr(char *, s32);
extern s32 lib_strcmp(const char *, const char *);

asm(".extern D_003F6E0C, 4");
asm(".extern D_003F6E10, 4");
extern s32 D_003F6E0C, D_003F6E10;
extern char *D_003FA93C;
extern char D_003A51E8[], D_00575A18[], D_006D5650[];
extern Goal D_004BFF40[3];
extern s32 D_004BFF70[4];
extern char *D_003A67E8[];

void FUN_0010ed00(s32 x, s32 y, char *name, char *goals, char *banned, char *cut) {
    s32 i;
    char *s;
    char *p;

    D_003F6E0C = x;
    D_003F6E10 = y;
    D_003FA93C = cut;
    lib_memset(D_003A51E8, 0, 16);
    if (name != 0) {
        lib_strcpy(D_003A51E8, name);
    } else {
        lib_strcpy(D_003A51E8, D_00575A18);
    }
    for (i = 0; i < 3; i++) {
        lib_memset(&D_004BFF40[i], 0, 12);
    }
    if (goals != 0) {
        s32 n = 0;
        lib_strcpy(D_006D5650, goals);
        s = D_006D5650;
        do {
            p = lib_strchr(s, ',');
            if (p != 0) {
                *p = 0;
            }
            lib_strcpy(D_004BFF40[n].name, s);
            if (p == 0) {
                break;
            }
            s = p + 1;
            n++;
        } while (1);
    }
    D_004BFF70[0] = D_004BFF70[1] = D_004BFF70[2] = D_004BFF70[3] = -1;
    if (banned != 0) {
        s32 n = 0;
        s32 k;
        lib_strcpy(D_006D5650, banned);
        s = D_006D5650;
        for (;;) {
            p = lib_strchr(s, ',');
            if (p != 0) {
                *p = 0;
            }
            for (k = 0; k < 15; k++) {
                if (lib_strcmp(s, D_003A67E8[k]) == 0) {
                    D_004BFF70[n] = k;
                    break;
                }
            }
            if (p == 0) {
                break;
            }
            s = p + 1;
            n++;
        }
    }
}
