#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

extern void run_global_constructors(void);
extern void FUN_00176d30(void);
extern void FUN_0031c290(void);
extern void FUN_0031c410(s32);
extern void FUN_00147768(f32);
extern void FUN_00147e28(char *, s32);
extern void FUN_00148108(s32);
extern s32 FUN_0031c758(void);
extern char *lump_get(char *);
extern void *lump_get_entry(char *, char *, s32);
extern void debug_print(s32, const char *, ...);
extern void FUN_00117e48(s32, char **);
extern void pad_read_all(void);
extern void FUN_00147710(void);
extern void FUN_00161ea8(void);
extern void FUN_00169b00(void);
extern void FUN_00179988(s32);
extern u32 FUN_00352f10(void);
extern u32 FUN_00352f80(void);
extern void FUN_00320d28(void);
extern void FUN_001484b0(void);
extern void FUN_001750a8(s32);
extern s32 FUN_0031c680(char *, s32);
extern void FUN_00176d40(void);
extern void FUN_00175148(s32);
extern void core_main_loop(void);

extern char D_003C9F10[];
extern char D_003CA2C0[];
extern char D_003CA2D0[];
extern char D_003CA2E8[];
extern char D_003CA2F8[];
extern char D_003CA310[];
extern char D_003CA330[];
extern char D_003CA340[];
extern char D_003CA360[];
extern char D_003CA370[];
extern char D_003CA380[];
extern char D_003CA390[];
extern char D_003CA3A0[];
extern char D_003CA3B0[];
extern char D_003CA3C0[];
extern char D_003CA3D0[];
extern char D_003CA3E0[];
extern char D_003CA3F0[];
extern char D_003CA400[];
extern char D_003CA410[];
extern char D_003CA420[];
extern char D_003CA430[];
extern char D_003CA440[];
extern char D_003CA450[];
extern char D_003CA460[];
extern char D_003CA470[];
extern char D_003CA480[];
extern char D_003F6FE8[];
extern char D_003F6FF0[];
extern char D_003F6FF8[];
extern char D_00575A18[];

asm(".extern D_003F6EC8, 4");
asm(".extern D_003F6E88, 4");
asm(".extern D_003F6EFC, 4");
extern s32 D_003F6EC8;
extern s32 D_003F6E88;
extern s32 D_003F6E98;
extern s8 D_003F6E9F;
extern s32 D_003F6EA0;
extern char *D_003F6EFC;
extern s32 D_003F72B4;
extern s16 *D_003F7378;
extern s32 D_003F7380;
extern s16 *D_003F7580;
extern s16 *D_003F7584;
extern s16 *D_003F7588;
extern s8 D_003F7D52;
extern s32 D_003F85F8;
extern void *D_003FAA5C;
extern s32 D_003FABF0;
extern void *D_003FAC0C;
extern void *D_003FAC10;
extern void *D_003FAC14;
extern void *D_003FAC18;
extern void *D_003FAC1C;
extern void *D_003FAC20;
extern void *D_003FAC24;
extern void *D_003FAC28;

/* O ps2eeas completa os laços curtos; o delay slot explícito evita o nop a mais do pad_short_loops. */
#ifdef __mips__
#define SLOT_INICIO() asm volatile(".set noreorder")
#define SLOT_FIM() asm volatile("nop\n\t.set reorder")
#else
#define SLOT_INICIO()
#define SLOT_FIM()
#endif

static inline void meminfo(const char *msg) {
    u32 livre = FUN_00352f10() >> 10;
    debug_print(2, msg, livre, FUN_00352f80() >> 10);
}

s32 core_main(s32 argc, char **argv) {
    s32 i;

    run_global_constructors();
    FUN_00176d30();
    FUN_0031c290();
    FUN_0031c410(0);
    FUN_00147768(1.0f);
    FUN_00147e28(D_003C9F10, 0xBEE);
    FUN_00148108(0);
    D_003F7380 = FUN_0031c758();
    if (D_003F6EC8 != -1) {
        D_003F7380 = D_003F6EC8;
    }
    lump_get(D_003CA2C0);
    D_003F7580 = lump_get_entry(D_003CA2C0, D_003CA2D0, 1);
    D_003F7584 = lump_get_entry(D_003CA2C0, D_003CA2E8, 1);
    D_003F7588 = lump_get_entry(D_003CA2C0, D_003CA2F8, 1);
    D_003F7378 = D_003F7584;
    debug_print(2, D_003CA310, *D_003F7588, *D_003F7584, *D_003F7580);
    D_00575A18[0] = 0;
    D_00575A18[9] = 0;
    D_00575A18[0x12] = 0;
    D_003F6EA0 = 1;
    FUN_00117e48(argc, argv);
    lump_get(D_003CA330);
    lump_get(D_003CA340);
    D_003F6E98 = 1;
    pad_read_all();
    i = 59;
    do {
        pad_read_all();
        i--;
        SLOT_INICIO();
        FUN_00147710();
        SLOT_FIM();
    } while (i >= 0);
    FUN_00161ea8();
    FUN_00169b00();
    FUN_00179988(0);
    meminfo(D_003CA360);
    FUN_00320d28();
    __builtin_memcpy(D_00575A18, D_003F6FE8, 6);
    FUN_001484b0();
    FUN_001750a8(100);
    D_003F6EFC = lump_get(D_003F6FF0);
    lump_get(D_003CA370);
    lump_get(D_003CA380);
    lump_get(D_003CA390);
    lump_get(D_003CA3A0);
    lump_get(D_003CA3B0);
    lump_get(D_003CA3C0);
    lump_get(D_003CA3D0);
    FUN_001750a8(50);
    D_003FAC28 = lump_get_entry(D_003CA3E0, D_003CA3F0, 1);
    D_003FAA5C = lump_get_entry(D_003CA3E0, D_003CA400, 1);
    D_003FAC0C = lump_get_entry(D_003F6FF0, D_003CA410, 1);
    D_003FAC10 = lump_get_entry(D_003F6FF0, D_003CA420, 1);
    D_003FAC14 = lump_get_entry(D_003F6FF0, D_003CA430, 1);
    D_003FAC18 = lump_get_entry(D_003F6FF0, D_003CA440, 1);
    D_003FAC1C = lump_get_entry(D_003F6FF0, D_003CA450, 1);
    D_003FAC20 = lump_get_entry(D_003F6FF0, D_003CA460, 1);
    D_003FAC24 = lump_get_entry(D_003F6FF0, D_003CA470, 1);
    D_003F72B4 = 5;
    if (D_003F6E88 != 0) {
        D_003F6E9F = 1;
        return 0;
    }
    if (FUN_0031c680(D_003F6FF8, 0) != 0) {
        D_003F7D52 = 1;
    }
    meminfo(D_003CA480);
    FUN_00147e28(D_003C9F10, 0xD10);
    D_003F85F8 = 2;
    D_003FABF0 = 1;
    FUN_00176d40();
    for (;;) {
        FUN_00175148(5);
        SLOT_INICIO();
        core_main_loop();
        SLOT_FIM();
    }
}
