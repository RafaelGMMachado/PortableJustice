/* Carrega os recursos dos heróis escolhidos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FA178, 4");
asm(".extern D_003F75AC, 4");
asm(".extern D_003F75C4, 4");
asm(".extern D_003F7EE8, 4");

struct Mgr;
typedef struct VT {
    char pad0[0x20];
    s16 delta;      /* 0x20 */
    s16 index;
    void (*fn)(void *, s32 (*)(char *));    /* 0x24 */
} VT;
typedef struct Mgr { VT *vt; } Mgr;

typedef struct Row { s32 kind; char p[0xB4]; } Row;     /* 0xB8 */
typedef struct HeroRes { char *name[6]; } HeroRes;      /* 0x18 */

extern char D_003CDEE0[];
extern char D_003CDF00[];
extern char D_003CDF10[];
extern char D_003F7628[];
extern char D_003F7630[];
extern s32 D_003F6E98;
extern s32 D_003FA178;
extern s32 D_003F75AC;
extern s32 D_003F75C4;
extern s32 D_003F7EE8;
extern s32 D_003F85F8;
extern Mgr *D_003F7540;
extern Row D_006C2D60[];
extern HeroRes D_003A9C20[];

extern void debug_print(s32, const char *, ...);
extern void gads_manager_create(void);
extern s32 FUN_00160898(char *);
extern void lump_get(char *);
extern void FUN_00148d78(s32);
extern void FUN_00148dd0(s32);
extern void FUN_00148dd8(void);
extern void FUN_001c0380(s32);
extern char *FUN_001bf978(char *, s32, s32, s32);
extern s32 lib_strstr(const char *, const char *);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_0017b418(void);
extern s32 FUN_001651b0(s32);
extern void FUN_00350a48(const char *, ...);
extern void FUN_00160c38(s32);

static inline Mgr *mgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void set_filter(Mgr *m, s32 (*fn)(char *))
{
    m->vt->fn((char *)m + m->vt->delta, fn);
}

s32 FUN_00160988(void)
{
    s32 i, j;

    debug_print(2, D_003CDEE0);
    D_003FA178 = 0;
    if (D_003F6E98 != 0) {
        if (D_003F75AC == 0)
            set_filter(mgr(), FUN_00160898);
        lump_get(D_003CDF00);
    }
    if (D_003F75AC != 0)
        FUN_00148d78(1);
    for (i = 0; i < D_003F85F8; i++) {
        s32 kind;

        if (D_003F75AC != 0) {
            FUN_00148dd0(i);
            FUN_00148dd8();
        }
        kind = D_006C2D60[i].kind;
        if (D_003F75C4 != 0)
            FUN_001c0380(kind);
        lump_get(FUN_001bf978(0, kind, 0, 0));
        for (j = 1; D_003A9C20[kind].name[j] != 0; j++) {
            char *name = D_003A9C20[kind].name[j];

            if (lib_strstr(name, D_003F7628))
                lump_get(FUN_001bf978(name, kind, 1, 0));
            else if (lib_strstr(name, D_003F7630))
                lump_get(FUN_001bf978(name, kind, 2, 0));
            else
                lump_get(name);
        }
        if (i == 0) {
            s32 a = FUN_0017b4e0();
            s32 b = FUN_0017b418();

            FUN_00350a48(D_003CDF10, a, b, FUN_001651b0(1));
        }
        FUN_00160c38(i);
    }
    D_003F75C4 = 0;
    D_003F7EE8 = 0;
    if (D_003F75AC != 0)
        FUN_00148d78(0);
    set_filter(mgr(), 0);
    return 1;
}
