/* FUN_00169960: carrega a tabela de 5 entradas do slot i a partir das chaves do objeto.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Key {
    s32 _00;
    s32 val;        /* 0x04 */
} Key;

typedef struct Slot {
    s32 type;       /* 0x00 */
    char _04[0xB8 - 4];
} Slot;

typedef struct Entry {
    s32 a;          /* 0x00 */
    s32 b;          /* 0x04 */
    char name[0x10];/* 0x08 */
} Entry;

extern char D_003CEB20[], D_003CF1A8[];
asm(".extern D_003F7958, 8");
extern s32 D_003F7958[2];
extern Slot D_006C2D60[];
extern Entry D_00575AD8[][5];
extern char *D_003A55A8[][5];

extern Key *lump_find_entry(void *, char *, s32);
extern s32 FUN_001cd0f0(s32);
extern char *FUN_001aa628(s32, s32);
extern void *lib_memset(void *, s32, u32);
extern char *lib_strcpy(char *, const char *);
extern u32 lib_strlen(const char *);
extern char *lib_strncpy(char *, const char *, u32);
extern char *lib_strcat(char *, const char *);

void FUN_00169960(s32 i, void *obj)
{
    char buf[0x20];
    char buf2[0x40];
    Entry *e;
    Key *k;
    s32 type;
    s32 n;
    s32 j;

    D_003F7958[i] = lump_find_entry(obj, D_003CEB20, 1)->val;
    type = D_006C2D60[i].type;
    n = FUN_001cd0f0(i);
    for (j = 0; j < n; j++) {
        e = &D_00575AD8[i][j];
        lib_memset(buf, 0, sizeof(buf));
        lib_strcpy(buf, D_003A55A8[type][j]);
        e->a = lump_find_entry(obj, buf, 1)->val;
        lib_memset(buf2, 0, sizeof(buf2));
        lib_strncpy(buf2, buf, lib_strlen(buf) - 4);
        lib_strcat(buf2, D_003CF1A8);
        k = lump_find_entry(obj, buf2, 1);
        if (k != 0)
            e->b = k->val;
        else
            e->b = 0;
        lib_strcpy(e->name, FUN_001aa628(type, j));
    }
}
