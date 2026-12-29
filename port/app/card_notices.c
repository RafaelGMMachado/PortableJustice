// Os avisos do PS2 sobre o cartão de memória que não fazem sentido no PC, onde os saves são arquivos gravados na hora: "Reading the memory card", que
// segurava a abertura por 2 segundos, e "Auto-Save System", na primeira gravação. O que vem depois deles continua igual.
#include "../../decomp/include/function_names.h"
#define FUN_0014fed8 port_card_check
#define FUN_0016d020 port_card_window
#define FUN_0016cb70 port_card_show
#include "../../decomp/src/FUN_0014fed8.c"
#undef FUN_0014fed8
#undef FUN_0016d020
#undef FUN_0016cb70
extern Screen *hud_pause_message_show(char *, char *, s32);
extern void hud_queue_remove(Screen *, s32);

static Screen none;  // a janela da leitura; a do problema com o cartão, que tem título, é a do jogo

Screen *port_card_window(char *title, char *text, s32 kind) { return title ? hud_pause_message_show(title, text, kind) : &none; }

void port_card_show(Screen *screen, s32 kind)
{
    if (screen != &none)
        hud_queue_remove(screen, kind);
}

s32 frontend_check_card(void)
{
    const s32 done = port_card_check();
    if (D_003F740C == 2)
        D_003FAB60 = 0;  // a espera
    return done;
}

#define FUN_002969a0 port_no_notice
#include "../../decomp/src/FUN_0019a260.c"

s32 port_no_notice(void *messages, s32 icon, s8 *title, s32 *text, s32 kind, s32 time) { return 0; }
