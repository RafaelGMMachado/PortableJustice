/* Passos da checagem de cartao de memoria na abertura do frontend; devolve 1 quando termina. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Screen { u8 p0[0x52C]; s32 id; } Screen;

#ifdef __mips__
__asm__(".extern D_003F740C, 1");
__asm__(".extern D_003F7410, 4");
__asm__(".extern D_003F7414, 4");
__asm__(".extern D_003F7418, 4");
#endif
extern s8 D_003F740C;       /* passo atual */
extern s32 D_003F7410;      /* tela aberta */
extern s32 D_003F7414;      /* botao escolhido */
extern s32 D_003F7418;
extern s32 D_003FAB60;      /* espera */
extern s32 D_003FA240;
extern s8 D_003FBF4A;
extern void *D_003F7AE0;
extern char D_003CBCE8[], D_003CBCF8[], D_003F7450[], D_003F7458[], D_003F7460[];

extern s32 card_command(s32, s32 *, s32);
extern Screen *hud_pause_message_show(char *, char *, s32);
extern void hud_queue_remove(Screen *, s32);
extern void FUN_0016ca28(Screen *, s32, char *, void (*)(), s32);
extern void FUN_0016ba78(Screen *, f32);
extern Screen *FUN_00171380(void *, s32);
extern void FUN_00147c78(s32);
extern void func_0014FEC0();

s32 frontend_check_card(void)
{
    switch (D_003F740C) {
    case 0:
        card_command(1, 0, 0);
        D_003F740C++;
        break;
    case 1:
        if (card_command(0x14, 0, 0))
            return 0;
        if (D_003FBF4A) {
            Screen *o;

            card_command(10, 0, 0);
            o = hud_pause_message_show(0, D_003F7450, 0);
            hud_queue_remove(o, 0);
            D_003FAB60 = 120;
            D_003F7410 = o->id;
            D_003F740C++;
        } else {
            return 1;
        }
        break;
    case 2:
        D_003FAB60--;
        if (card_command(0x14, 0, 0))
            return 0;
        if (D_003FAB60 >= 0)
            return 0;
        if (D_003F7410) {
            Screen *o = FUN_00171380(D_003F7AE0, D_003F7410);

            if (o)
                FUN_0016ba78(o, 0.0f);
            D_003F7410 = 0;
        }
        if (card_command(0x17, 0, 0)) {
            D_003F740C++;
        } else {
            card_command(6, 0, 0);
            D_003F740C = 98;
        }
        break;
    case 3: {
        s32 r = 0;

        card_command(7, &r, 0);
        if (r) {
            Screen *o;

            D_003FA240 = card_command(9, 0, 0);
            o = hud_pause_message_show(D_003CBCE8, D_003CBCF8, 0);
            hud_queue_remove(o, 0);
            FUN_0016ca28(o, 0x40, D_003F7458, func_0014FEC0, 0);
            FUN_0016ca28(o, 0x10, D_003F7460, func_0014FEC0, 0);
            FUN_0016ba78(o, -1.0f);
            D_003F7414 = -1;
            D_003F7410 = o->id;
            D_003F740C++;
        } else {
            D_003F740C = 99;
        }
        break;
    }
    case 4:
        if (D_003F7414 >= 0) {
            if (D_003F7418 < 0) {
                if (D_003F7414 == 0x40) {
                    FUN_00147c78(8);
                    D_003F740C = 99;
                    break;
                }
                D_003F740C = 0;
            }
            D_003F7418--;
        }
        break;
    case 98:
        if (card_command(0x14, 0, 0))
            return 0;
        D_003F740C++;
        break;
    case 99:
        D_003F740C++;
        break;
    case 100:
        D_003F740C++;
        break;
    case 101:
        D_003F740C++;
        return 1;
    }
    return 0;
}
