#include "../include/function_names.h"
#include "../include/common.h"

/* Lista dos arquivos do disco. Nomes sao hipoteses. */
typedef struct FileEntry { char name[0x10]; s32 lba; s32 size; char p18[8]; } FileEntry;
typedef struct FileList { FileEntry e[1000]; s32 n; } FileList;

asm(".extern D_003F7BB4, 4");
extern FileList *D_003F7BB4;
extern u8 D_003F5A81[];
extern const char D_003F7BC8[];
extern s32 lib_sprintf(char *buf, const char *fmt, ...);
extern s32 lib_strcmp(const char *a, const char *b);

static inline s32 upper(s32 c) { return (D_003F5A81[c] & 2) ? c - 0x20 : c; }

/* 1 se o arquivo existe na lista do disco. */
s32 disc_file_list(const char *name)
{
    char buf[0x50];
    char *p;
    s32 i;

    lib_sprintf(buf, D_003F7BC8, name);
    for (p = buf; *p; p++)
        *p = upper(*p);
    for (i = 0; i < D_003F7BB4->n; i++)
        if (lib_strcmp(buf, D_003F7BB4->e[i].name) == 0)
            break;
    return i != D_003F7BB4->n;
}
