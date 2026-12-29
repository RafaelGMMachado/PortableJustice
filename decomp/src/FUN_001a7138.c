#include "../include/function_names.h"
#include "../include/common.h"

/* Conferência dos sons por quadro: avisa e solta as entradas marcadas da tabela de sons. */
typedef struct Som { char name[80]; } Som;

extern s32 menu_movie_is_playing(void);
extern s32 FUN_0014fd40(void);
extern u32 stream_flags(s32);
extern s32 stream_state(s32);
extern Som *FUN_001a3508(void);
extern char *lib_strstr(const char *, const char *);
extern void debug_print(s32, const char *, ...);
extern void FUN_001a12b0(char *, s32);
extern void FUN_001a11a0(s32, s32, s32);

asm(".extern D_003F8070, 4");
extern s32 D_003F8070, D_003F7370;
extern char D_003D3980[], D_003D39C0[], D_003D39E0[], D_003F8078[], D_003F8080[];

void FUN_001a7138(void) {
    s32 i;
    Som *t, *s;

    if (menu_movie_is_playing() != 0) {
        return;
    }
    if (FUN_0014fd40() != 0) {
        return;
    }
    if (!(stream_flags(2) & 0x20)) {
        D_003F8070--;
    }
    if (D_003F8070 == 0) {
        D_003F8070 = -1;
        debug_print(8, D_003D3980);
        t = FUN_001a3508();
        if (t != 0) {
            for (i = 0; t[i].name[0] != 0; i++) {
                s = &t[i];
                if (lib_strstr(s->name, D_003F8078) != 0) {
                    debug_print(8, D_003D39C0, s->name);
                    FUN_001a12b0(s->name, 35);
                }
            }
        }
    }
    if ((D_003F7370 & 15) == 0 && stream_state(0) == 0) {
        s32 i;
        Som *t;
        t = FUN_001a3508();
        if (t != 0) {
            for (i = 0; t[i].name[0] != 0; i++) {
                if (lib_strstr(t[i].name, D_003F8080) != 0) {
                    break;
                }
            }
            if (t[i].name[0] != 0) {
                debug_print(8, D_003D39E0, t[i].name);
                FUN_001a11a0(0, i, 3);
            }
        }
    }
}
