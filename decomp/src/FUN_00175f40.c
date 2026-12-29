#include "../include/function_names.h"
#include "../include/common.h"

/* Lista dos arquivos do disco. Nomes sao hipoteses. */
typedef struct FileEntry { char name[0x10]; s32 lba; s32 size; char p18[8]; } FileEntry;
typedef struct FileList { FileEntry e[1000]; s32 n; } FileList;

extern char D_003FADF8[4];
extern const char D_003D0360[];
extern const char D_003D03B8[];
extern s32 sceCdRead(s32 lba, s32 n, void *buf, char *status);
extern void sceCdSync(s32 mode);
extern s32 FUN_00175f10(u8 *p, s32 off);
extern void FUN_00350a48(const char *msg, ...);
extern void FUN_00344848(s32 code) __attribute__((noreturn));
extern char *lib_strcpy(char *dst, const char *src);
extern void debug_print(s32 type, const char *msg, ...);

/* Le o diretorio ISO 9660 (`n` setores a partir de `lba`) para a lista. */
void FUN_00175f40(FileList *self, s32 lba, s32 n)
{
    u8 raw[0x900];
    char name[0x40];
    u8 *sec = (u8 *)(((__PTRDIFF_TYPE__)raw + 0xFF) & -0x100);
    s32 i;

    self->n = 0;
    for (i = 0; i < n; i++) {
        s32 o;

        sceCdRead(lba + i, 1, sec, D_003FADF8);
        sceCdSync(0);
        o = 0;
        while (sec[o] != 0) {
            s32 len, j, k, end, pos, size;

            len = sec[o + 0x20] + 0x20;
            end = o + len;
            k = 0;
            for (j = o + 0x21; j <= end; j++)
                name[k++] = sec[j];
            name[k] = 0;
            pos = FUN_00175f10(sec, o + 2);
            size = FUN_00175f10(sec, o + 10);
            if (self->n >= 1000) {
                FUN_00350a48(D_003D0360, self->n, 1000);
                FUN_00344848(0);
            }
            lib_strcpy(self->e[self->n].name, name);
            self->e[self->n].lba = pos;
            self->e[self->n].size = size;
            self->n++;
            debug_print(2, D_003D03B8, name, size, pos);
            o += sec[o];
        }
    }
}
