/* Abre um stream numa entrada livre do heap de som. */
#include "../include/function_names.h"
#include "../include/common.h"

struct Part {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 x24;
    s32 x28;
    s32 x2c;
    s32 count;
};
struct Heap {
    char name[0x18];
    s32 size;
    s32 x1c;
    s32 used;
    s32 x20;
    s32 free;
    char p2c[0x18];
    struct Part parts[8];
    s32 count;
};
extern struct Heap D_0069ACD0[];
extern char D_003D3150[];
extern char D_003D3170[];
void debug_print(s32, void *, ...);
s32 disc_find_file(const char *, s32 *, s32 *, s32);
void FUN_00118290(s32, char *);
char *lib_strcpy(char *, const char *);
void FUN_001a1d98(s32);

void FUN_001a1668(s32 n, char *name, s32 id, s32 rate, s32 bytes, s32 a5, s32 a6, s32 a7)
{
    s32 off;
    s32 len;
    s32 i;

    debug_print(8, D_003D3150, id, bytes >> 10, rate >> 10);
    i = D_0069ACD0[n].count;
    if (i < 8) {
        if (!disc_find_file(name, &off, &len, 0)) {
            FUN_00118290(0, name);
            debug_print(8, D_003D3170, name);
            return;
        }
        len = (len + 15) & ~15;
        lib_strcpy(D_0069ACD0[n].parts[i].name, name);
        D_0069ACD0[n].parts[i].count = id;
        D_0069ACD0[n].parts[i].x14 = rate;
        D_0069ACD0[n].parts[i].x1c = rate;
        D_0069ACD0[n].parts[i].x24 = a5;
        D_0069ACD0[n].parts[i].x2c = a7;
        D_0069ACD0[n].parts[i].x28 = a6;
        D_0069ACD0[n].parts[i].used = bytes >= 0 ? bytes : len;
        D_0069ACD0[n].parts[i].size = D_0069ACD0[n].parts[i].used;
        D_0069ACD0[n].count++;
        FUN_001a1d98(n);
    }
}
