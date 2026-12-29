#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {            /* sceMcTblGetDir */
    u8 dates[16];
    u32 size;               /* 0x10 */
    u32 attr[3];
    char name[32];          /* 0x20 */
} McEntry;

typedef struct { s32 name[4]; s8 empty; char pad[35]; } SaveSlot;   /* 0x34 bytes */
typedef struct { s32 a, b; } Text8;

extern McEntry D_005CDB80[];
extern SaveSlot D_006D05A0[];
extern Text8 D_003F9F10[];
extern s32 D_003FAEB4;
extern s32 D_003FAEC4;
extern char D_003EBE80[], D_003EBEA0[], D_003EBEC0[], D_003EBED0[];
extern char D_003EBCB0[], D_003EBC10[], D_003EBC90[], D_003EBCA0[], D_003F9F08[];

extern s32 debug_print(s32, char *, ...);
extern s32 lib_strcmp(char *, char *);            /* strcmp */
extern char *lib_strstr(char *, char *);          /* strstr */
extern s32 FUN_0019a038(void);
extern s32 lib_sscanf(char *, char *, s32 *);     /* sscanf */
extern void *lib_memset(void *, s32, u32);        /* memset */

/* Confere nome e tamanho de cada arquivo do save; devolve 1 se algum está corrompido. */
s32 card_check_files(void)
{
    s32 bad = 0;
    s32 i;
    s32 slot;

    debug_print(0x8000, D_003EBE80);
    for (i = 0; i < D_003FAEC4; i++) {
        char *name = D_005CDB80[i].name;
        McEntry *e = &D_005CDB80[i];
        debug_print(0x8000, D_003EBEA0, i + 1, D_003FAEB4, name, e->size);
        if (lib_strcmp(D_003EBCB0, name) == 0 && e->size != 0x3C4) {
            debug_print(0x8000, D_003EBEC0);
            bad = 1;
            break;
        } else if (lib_strcmp(D_003EBC10, D_005CDB80[i].name) == 0 && D_005CDB80[i].size != 0x8398) {
            debug_print(0x8000, D_003EBEC0);
            bad = 1;
        } else if (lib_strstr(D_005CDB80[i].name, D_003F9F08) && (&D_005CDB80[i])->size != FUN_0019a038() + 4) {
            debug_print(0x8000, D_003EBEC0);
            if (lib_sscanf(D_005CDB80[i].name, D_003EBCA0, &slot) == 1) {
                lib_memset(&D_006D05A0[slot], 0, 0x34);
                *(Text8 *)D_006D05A0[slot].name = D_003F9F10[0];
            }
        } else if (lib_strstr(D_005CDB80[i].name, D_003EBC90) && D_005CDB80[i].size != 0x138) {
            debug_print(0x8000, D_003EBEC0);
            bad = 1;
        } else {
            debug_print(0x8000, D_003EBED0);
        }
    }
    return bad;
}
