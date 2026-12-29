/* Início do quadro: marca "desenhando", guarda a lista anterior na fila de exibição e abre a próxima
   lista de comandos no buffer do quadro (sem passar pela cache). Mesma fila da FUN_00147e60. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;

typedef struct Slot { s32 busy; void *list; s32 arg; s32 frame; } Slot;
typedef struct Queue {
    s32 open;       /* 0x00 */
    s32 color;      /* 0x04 */
    s32 mode;       /* 0x08 */
    s32 fC;
    s32 list;       /* 0x10: cópia de color */
    s32 arg;        /* 0x14: cópia de mode */
    Slot slot[2];   /* 0x18 */
    s32 shown;      /* 0x38 */
    s32 cur;
} Queue;

asm(".extern D_003F731C, 4");
asm(".extern D_003F728C, 4");
asm(".extern D_003F72E4, 1");
asm(".extern D_003FAA68, 4");
extern s32 D_003F731C, D_003F728C;
extern volatile u8 D_003F72E4;
extern struct { s32 n; } D_003F7370;
extern u8 *D_003FAA64, *D_003FAA68;
extern volatile Queue D_004D5B78;
extern u8 D_004D5C00[2][0x445C0];
extern void dma_list_begin_frame(void);

#ifdef __mips__
#define UNCACHED(p) ((u8 *)((__PTRDIFF_TYPE__)(p) | 0x30000000))
#else
#define UNCACHED(p) (p)
#endif


void display_begin_frame(void)
{
    D_003F731C = 1;
    dma_list_begin_frame();
    D_004D5B78.fC = 1;
    if (D_004D5B78.open) {
        D_004D5B78.arg = D_004D5B78.mode;
        D_004D5B78.list = D_004D5B78.color;
    } else {
        D_004D5B78.arg = 0;
        D_004D5B78.list = 0;
    }
    D_004D5B78.open = 0;
    D_003FAA64 = D_003FAA68 = UNCACHED(D_004D5C00[D_003F7370.n & 1]);
    D_004D5B78.open = 1;
    D_004D5B78.mode = ({ s32 m; if (D_003F728C) m = 0; else m = (s8)D_003F72E4; m; });
    D_004D5B78.color = D_003F728C;
}
