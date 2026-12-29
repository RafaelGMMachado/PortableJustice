#include "../include/function_names.h"
#include "../include/common.h"

/* Fim do quadro: espera o anterior sair, põe a lista atual na fila de exibição e mede o tempo. */
#define T0_COUNT (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10000000)

/* O ps2eeas completa os laços curtos; o delay slot explícito evita o nop a mais do pad_short_loops. */
#ifdef __mips__
#define SLOT_INICIO() asm volatile(".set noreorder")
#define SLOT_FIM() asm volatile("nop\n\t.set reorder")
#else
#define SLOT_INICIO()
#define SLOT_FIM()
#endif

typedef struct Slot { s32 busy; void *list; s32 arg; s32 frame; } Slot;
typedef struct Queue {
    char p0[0xC];
    s32 fC;
    void *list;     /* 0x10 */
    s32 arg;
    Slot slot[2];   /* 0x18 */
    s32 shown;      /* 0x38 */
    s32 cur;
} Queue;

extern void FUN_0031c410(s32);
extern void FUN_00147e28(char *, s32);
extern void FUN_0011a580(void);
extern void sceGsSyncPath(s32, s32);
extern void texture_queue_flush(void);
extern void FUN_00148108(s32);
extern s32 WaitSema(s32);
extern s32 PollSema(s32);
extern s32 FUN_00353bb8(void);
extern s32 FUN_00353c08(void);
extern s32 menu_movie_is_playing(void);
extern void display_copy_to_screen(s32, void *, s32);
extern void FUN_00147c78(s32);
extern void FUN_00147710(void);

asm(".extern D_003F72B4, 4");
asm(".extern D_003F731C, 4");
asm(".extern D_003F728C, 4");
asm(".extern D_003F732C, 4");
asm(".extern D_003F7330, 4");
extern s8 D_003F6F38, D_003F7EC8;
extern char D_003CBA98[];
extern struct { s32 n; } D_003F7370;
extern s32 D_003F731C, D_003F728C, D_003F732C, D_003F7330, D_003F6ED0, D_003F72B4;
extern s32 D_003FAAA4;
/* O mesmo global sem tamanho: a carga sai em duas instruções e a conta do laço curto fecha. */
extern s32 semaVblank[] asm("D_003FAAA4");
extern u32 D_003FAA88;
extern volatile Queue D_004D5B78;

void display_end_frame(s32 arg0, s32 arg1) {
    s32 idx, wait;
    void *list;

    FUN_0031c410(6);
    if (D_003F6F38 == 0) {
        FUN_00147e28(D_003CBA98, 0x706);
    }
    FUN_0011a580();
    D_003F731C = 0;
    D_003F7370.n++;
    sceGsSyncPath(0, 0);
    texture_queue_flush();
    {
        s32 t;
        if (D_003F728C != 0 && (t = T0_COUNT) < 9767) {
            D_003F732C += 9766 - t;
            if (D_003F732C >= 29299) {
                FUN_00148108(0);
            }
        } else {
            D_003F732C = 0;
        }
    }
    if (D_004D5B78.slot[D_004D5B78.cur].list != 0) {
        WaitSema(D_003FAAA4);
    }
    while (PollSema(D_003FAAA4) == semaVblank[0]) {
    }
    FUN_00353bb8();
    idx = 0;
    wait = 1;
    if (D_004D5B78.list == 0 && D_004D5B78.slot[0].list == 0) {
        if (D_004D5B78.slot[1].frame < D_004D5B78.slot[0].frame) {
            idx = 1;
        }
        wait = D_004D5B78.slot[idx].frame == D_004D5B78.shown;
    } else {
        wait = 1;
    }
    D_004D5B78.slot[idx].busy = 1;
    D_004D5B78.slot[idx].list = D_004D5B78.list;
    D_004D5B78.slot[idx].arg = D_004D5B78.arg;
    D_004D5B78.slot[idx].frame = D_003F7370.n;
    if (D_004D5B78.slot[idx].list != 0) {
        D_004D5B78.slot[idx ? 0 : 1].frame = 0;
    }
    D_004D5B78.fC = 0;
    list = D_004D5B78.list;
    FUN_00353c08();
    if (wait) {
        WaitSema(D_003FAAA4);
        D_003F7330 = 0;
    } else if (D_003F6ED0 == 0) {
        if (D_003F7330++ > 30) {
            if (menu_movie_is_playing() == 0) {
                FUN_00148108(1);
                D_003F7330 = 0;
            }
        }
    }
    if (D_003F72B4 > 0) {
        D_003F72B4--;
    }
    {
        D_003FAA88 = (T0_COUNT + 4884) / 9766;
        T0_COUNT = 0;
    }
    display_copy_to_screen(idx, list, arg0);
    if (D_003F7EC8 != 0) {
        FUN_00147c78(1000);
        for (;;) {
            SLOT_INICIO();
            FUN_00147710();
            SLOT_FIM();
        }
    }
}
