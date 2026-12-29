/* Comando de script: toca o som e recarrega o temporizador das entradas ativas. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xC];
    /* 0x0C */ f32 value;
    /* 0x10 */ f32 next;
    char pad14[0x6C - 0x14];
    /* 0x6C */ void *owner;
    char pad70[0xB8 - 0x70];
} Slot;

extern s32 D_003F85F8;
extern Slot D_006C2D60[];
extern char D_003F6D48[];
extern char D_003C8418[];
extern void *lump_get_entry(char *a, char *b, s32 c);
extern s32 FUN_001a43f8(void *res, void *owner, f32 v);

s32 script_healPlayer(void)
{
    s32 i;

    FUN_001a43f8(lump_get_entry(D_003F6D48, D_003C8418, 1), D_006C2D60[0].owner, 1.0f);
    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].value > 0.0f)
            D_006C2D60[i].value = D_006C2D60[i].next;
    }
    return 0;
}
