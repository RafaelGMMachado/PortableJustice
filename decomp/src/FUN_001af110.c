#include "../include/function_names.h"
#include "../include/common.h"

/* Inicializa as tabelas do gerenciador de áudio/streaming e cria a sua thread (hipótese). */
asm(".extern D_003F8460, 4");

typedef struct Canal {
    void *vt;
    u16 a;
    u16 b;
    u16 c;
} Canal;

typedef struct No {
    s32 a;
    s32 b;
} No;

typedef struct ThreadParam {
    s32 status;
    void (*func)(void *);
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
} ThreadParam;

extern Canal D_006B44C0[16];
extern char D_006B4580[];
extern No D_006B45C0[0x500];
extern s32 D_003F8460;
extern s32 D_003FB110;
extern s32 D_003FB114;
extern s32 D_003FB118;
extern s8 D_006A6800[0x9C40];
extern s32 D_006B7740[17];
extern u8 D_006B6DC0[17][128];
extern u8 D_006B7640[256];
extern char D_006B0440[];
extern char D_006B04C0[];
extern ThreadParam D_006B78C0;

extern void *lib_memset(void *, s32, s32);
extern void texture_index_table_init(void);
extern void texture_thread_main(void *);
extern s32 CreateThread(ThreadParam *);
extern void FUN_0034f220(s32, void *);

void FUN_001af110(void)
{
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 m;

    D_003FB118 = 0;
    D_003FB114 = 0;
    for (i = 0; i < 16; i++) {
        D_006B44C0[i].vt = D_006B4580;
        D_006B44C0[i].a = 0;
        D_006B44C0[i].b = 0;
        D_006B44C0[i].c = 0;
    }
    for (n = 0; n < 0x500; n++)
        D_006B45C0[n].a = 0;
    D_003F8460 = 0;
    for (k = 0; k < 0x9C40; k++)
        D_006A6800[k] = -1;
    for (i = 0; i < 17; i++) {
        D_006B7740[i] = -1;
        for (j = 0; j < 128; j++)
            D_006B6DC0[i][j] = 0xFF;
    }
    for (m = 0; m < 256; m++)
        D_006B7640[m] = 0;
    lib_memset(D_006B0440, 0, 0x44);
    texture_index_table_init();
    if (D_003FB110 == 0) {
        D_006B78C0.func = texture_thread_main;
        D_006B78C0.stack = D_006B04C0;
        D_006B78C0.stackSize = 0x4000;
#ifdef __mips__
        {
            void *gp;

            asm volatile ("add %0,$0,$28" : "=r"(gp));
            D_006B78C0.gpReg = gp;
        }
#endif
        D_006B78C0.initPriority = 6;
        D_003FB110 = CreateThread(&D_006B78C0);
        FUN_0034f220(D_003FB110, 0);
    }
}
