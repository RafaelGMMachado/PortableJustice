/* FUN_003301d8: encerra a tela/partida atual e aplica a transição (hipótese).
   arg -2 = sem seguir para a próxima fase. */
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef int s32;
typedef float f32;

asm(".extern D_003FA198, 4");
asm(".extern D_003FA1A0, 1");
asm(".extern D_003FA158, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003F798C, 1");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003F6EFC, 4");
asm(".extern D_003FA1D8, 4");
asm(".extern D_003FA1B0, 4");

struct Entry {
    s32 f0;
    void *obj;
};

extern s32 D_003FA198;
extern s32 D_003FA224;
extern s32 D_003FA210;
extern u8 D_003FA1A0;
extern s32 D_003FA158;
extern s32 D_003FA1AC;
extern u8 D_003F78BF;
extern s8 D_003FA818;
extern s32 D_003FA174;
extern s32 D_003FA164;
extern u8 D_003F798C;
extern s32 D_003FA1A8;
extern void *D_003F6EFC;
extern s32 D_003FA1D8;
extern s32 D_003FA1B0;
extern char D_003ED798[];
extern char D_003ED7B0[];
extern char D_003ED7D8[];

extern void debug_print(s32, const char *, ...);
extern void save_checkpoint(s32);
extern void FUN_0032f6c0(s32);
extern void FUN_0032fb00(s32);
extern void FUN_0019bf68(s32);
extern void heap_shutdown_all(void);
extern struct Entry *lump_find_entry(void *, s32, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_0015f4d0(s32);
extern void FUN_0019ba58(void);
extern void FUN_00165d68(void);

void FUN_003301d8(s32 next)
{
    if (D_003FA198 > 0) {
        D_003FA198 = 0;
        debug_print(0x40000, D_003ED798, D_003FA224);
        if (D_003FA224 == -1) {
            debug_print(0x40000, D_003ED7B0);
            save_checkpoint(0);
        } else {
            debug_print(0x40000, D_003ED7D8);
            save_checkpoint(1);
        }
        D_003FA210 = 0;
    }
    D_003FA1AC = 1;
    D_003F78BF = D_003FA1A0;
    D_003FA174 = -1;
    D_003FA818 = -1;
    D_003FA164 = 0;
    D_003F798C = 0;
    FUN_0032f6c0(D_003FA158);
    FUN_0032fb00(D_003FA158);
    if (D_003FA1A8 != 0) {
        FUN_0019bf68(0);
    }
    heap_shutdown_all();
    if (next != -2) {
        FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003FA1D8, 1)->obj, 0, 1.0f);
        FUN_0015f4d0(next);
        if (D_003FA210 != 0) {
            D_003FA210 = 0;
            FUN_0019ba58();
        } else if (D_003FA1B0 != 0) {
            D_003FA1B0 = 0;
            FUN_00165d68();
        }
    }
}
