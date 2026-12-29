/* Desliga o gerente de sprites: solta os blocos de cache, imprime o estado da memoria e libera a area.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F845C, 1");
asm(".extern D_003F8460, 4");
asm(".extern D_003F84A8, 4");
asm(".extern D_003F84A4, 4");
asm(".extern D_003F8454, 4");
asm(".extern D_003F8458, 4");

typedef union Rel { s32 off; u8 *ptr; s32 *words; union Rel *rel; } Rel;

typedef struct FSprite {
    s16 width;      /* 0x00 */
    char p2[2];
    u16 blocks;     /* 0x04 */
    u16 size;       /* 0x06 */
    u16 flags;      /* 0x08 */
    u16 magic;      /* 0x0A */
    char pC[4];
    Rel data;       /* 0x10 */
    s32 cache;      /* 0x14 */
    s16 vram;       /* 0x18 */
    s16 slot;       /* 0x1A */
    s32 frame;      /* 0x1C: quadro do ultimo uso; -1 ao carregar */
} FSprite;
typedef struct Node { FSprite *owner; struct Node *next; } Node;

extern s8 D_003F845C;
extern s32 D_003F8454, D_003F8458, D_003F8460, D_003F84A4, D_003F84A8;
extern volatile s32 D_003FB120;
extern Node D_006B45C0[];
extern char D_003D5748[];
extern char D_003D5778[];
extern void FUN_00350a48(char *);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_0017b418(void);
extern void debug_print(s32, char *, ...);
extern void FUN_0017b3f0(void);
extern void heap_free(s32);

s32 sprite_manager_shutdown(void)
{
    s32 i;

    FUN_00350a48(D_003D5748);
    if (D_003F845C == 0)
        D_003F845C = 1;
    if (D_003F845C < 3)
        return 0;
    for (i = 0; i < 0x500; i++) {
        if (D_006B45C0[i].owner)
            D_006B45C0[i].owner->cache = 0;
        D_006B45C0[i].owner = 0;
    }
    D_003F8460 = 0;
    D_003FB120 = 0;
    D_003F84A8 = FUN_0017b4e0();
    D_003F84A4 = FUN_0017b418();
    debug_print(0x20, D_003D5778);
    FUN_0017b3f0();
    if (D_003F8454) {
        heap_free(D_003F8454);
        D_003F8454 = 0;
        D_003F8458 = 0;
    }
    return 0;
}
