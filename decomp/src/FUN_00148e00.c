#include "../include/function_names.h"
#include "../include/common.h"

/* Prepara o carregamento em blocos quando o nome confere. Nomes sao hipoteses. */
asm(".extern D_003F7388, 4");
asm(".extern D_003FAACA, 1");
asm(".extern D_003FAACC, 4");

extern char D_003F7390[];
extern char D_003F7398[];
extern char *D_003F7388;
extern char *D_003FAAC0;
extern char *D_003FAAC4;
extern s8 D_003FAAC8;
extern s8 D_003FAAC9;
extern s8 D_003FAACA;
extern s8 D_003FAACB;
extern s32 D_003FAACC;
extern s32 D_003FAAD0;
extern s32 D_003FABF0;
extern s32 D_004BFEC0[2][4];
extern s8 D_00561790[0x14];

extern s32 lib_strcmp(const char *, const char *);
extern char *FUN_0017b478(s32, const char *);
extern void * lib_memset(void *, s32, s32);

s32 FUN_00148e00(const char *name)
{
    s32 ok = lib_strcmp(name, D_003F7390) == 0;

    if (ok) {
        char *p = FUN_0017b478(2000000, D_003F7398);
        s32 n;
        s32 size;
        s8 *table;
        s32 m;
        s32 total;
        s32 i;

        D_003F7388 = p;
        D_003FAAC0 = p;
        D_003FAAC8 = 0;
        D_003FAAC9 = 0;
        D_003FAAC4 = p + 1000000;
        D_003FAAD0 = D_003FABF0 == 2;
        table = D_00561790;
        size = 0x14;
        /* Os dois asm vazios so ordenam: tabela e tamanho antes das quatro gravacoes, valor (a1) depois. */
        asm("" : "=r"(size), "=r"(table) : "0"(size), "1"(table), "m"(D_003FAAC4), "m"(D_003FAAD0));
        asm("" : "=m"(D_003FAAC9), "=r"(size) : "m"(D_003F7388), "m"(D_003FAAC0), "m"(D_003FAAC8), "m"(D_003FAAC9), "1"(size) : "$5");
        lib_memset(table, -1, size);
        D_003FAACB = D_004BFEC0[0][3] != -1 ? 4 : 3;
        n = D_003FAACB;
        m = 3;
        if (D_004BFEC0[1][3] != -1)
            m = 4;
        total = n + m;
        D_003FAACA = total;
        for (i = 0; i < D_003FAACA; i++) {
            if (i < D_003FAACB)
                D_00561790[i] = D_004BFEC0[0][i];
            else
                D_00561790[i] = D_004BFEC0[1][i - D_003FAACB];
        }
        D_00561790[0] = -1;
        if (D_003FAAD0)
            D_00561790[D_003FAACB] = -1;
        else
            D_00561790[1] = -1;
        D_003FAACC = 0;
    } else {
        D_003F7388 = 0;
    }
    return ok;
}
