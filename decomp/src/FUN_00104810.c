/* Marca (ou limpa) o aviso de um grupo de objetos nomeado por índice. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad[0x2C];
    /* 0x2C */ char *name;
    char pad30[0x2BC - 0x30];
    /* 0x2BC */ s32 flag;
} Inner;

typedef struct {
    char pad[0xC];
    /* 0x0C */ Inner *inner;
} Item;

extern void debug_print(s32 level, char *fmt, ...);
extern s32 lib_strcasecmp(char *a, char *b);
extern s32 D_003F9458;
extern Item *D_006C76F8[];
extern char D_003C8BB8[];
extern char D_003C8BC8[];
extern char D_003C8BD8[];
extern char D_003C8BE8[];
extern char D_003C8BF8[];
extern char D_003C8C30[];
extern char D_003C8C58[];
extern char D_003F6D68[];
extern char *D_003F736C;

s32 FUN_00104810(s32 n, s32 value)
{
    char *name;
    s32 i;

    if (n <= 0 || n > D_003F9458)
        return 0;
    name = 0;
    switch (n) {
    case 1:
        name = D_003C8BB8;
        break;
    case 2:
        name = D_003C8BC8;
        break;
    case 3:
        name = D_003C8BD8;
        break;
    case 4:
        name = D_003C8BE8;
        break;
    }
    for (i = 0; i < D_003F9458; i++) {
        Inner *p = D_006C76F8[i]->inner;

        if (lib_strcasecmp(p->name, name) == 0) {
            if (value < 0) {
                debug_print(4, D_003C8BF8, name, D_003F736C);
                p->flag = 1;
            } else {
                debug_print(4, D_003C8C30, name, value == 0 ? D_003C8C58 : D_003F6D68, D_003F736C);
                p->flag = value != 0;
                return 1;
            }
        } else if (value < 0)
            p->flag = 0;
    }
    return 1;
}
