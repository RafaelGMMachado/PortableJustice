/* FUN_00110808: reinicia o estado do menu de selecao (herois [2][4]) e registra o log. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Cape Cape;
typedef struct CapeVT {
    char p0[0x10];
    s16 d;
    s16 i;
    void (*del)(void *, s32);   /* 0x10: destrutor */
} CapeVT;
struct Cape {
    char p0[0x3D0];
    CapeVT *vt;                 /* 0x3D0 */
};
typedef struct Name6 { char c[6]; } Name6;

extern s32 D_003F6E08;
extern s32 D_003FA934;
extern s32 D_003FA950;
extern s32 D_003F7870;
extern u8 D_003F8534;
extern u8 D_003F7D90;
extern s32 D_004BFEC0[][2][4];
extern s32 D_004BFF20[2][4];
extern s32 D_004C0040_i[];
extern f32 D_004C0040[2][4];
extern void *D_004C0060[2][4];
extern Cape *D_004C00E0[2][4];
extern s32 D_004C0100[2][4];
extern char D_003A51E8[];
extern char D_00575A18[];
extern Name6 D_003F6E38[];
extern const char D_003C9B60[];

extern void task_characterSelectRunTask(void);
extern void FUN_00112e30(Cape *);
extern void FUN_00113170(Cape *, f32);
extern void task_remove(void (*)(void));
extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
extern void FUN_001c0380(s32);
extern char *lib_strcpy(char *, const char *);
extern void debug_print(s32, const char *, ...);

asm(".extern D_003F6E08, 4");
asm(".extern D_003FA934, 16");
asm(".extern D_003F7870, 16");
asm(".extern D_003F8534, 16");
asm(".extern D_003F7D90, 16");

void character_select_reset(void) {
    s32 i;
    s32 j;
    s32 v;
    Cape *cape;
    const char *fmt;
    s32 a;

    D_003F6E08 = 0;
    D_003FA934 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            v = D_004BFF20[i][j];
            D_004BFEC0[D_003FA950][i][j] = v;
            if (v < 7)
                FUN_001c0380(v);
            D_004C0060[i][j] = 0;
            if (D_004C00E0[i][j]) {
                FUN_00113170(D_004C00E0[i][j], D_004C0040[i][j]);
                FUN_00112e30(D_004C00E0[i][j]);
                cape = D_004C00E0[i][j];
                if (cape)
                    cape->vt->del((char *)cape + cape->vt->d, 3);
                D_004C00E0[i][j] = 0;
                D_004C0100[i][j] = 0;
            }
        }
    }
    task_remove(task_characterSelectRunTask);
    if (D_003A51E8[0])
        lib_strcpy(D_00575A18, D_003A51E8);
    else
        *(Name6 *)D_00575A18 = D_003F6E38[0];
    fmt = D_003C9B60;
    a = FUN_0017b418();
    debug_print(0x40000, fmt, a, FUN_0017b4e0());
    D_003F7870 = 0;
    D_003F7D90 = 1;
    D_003F8534 = 1;
}
