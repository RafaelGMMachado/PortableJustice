/* FUN_001171a8: laco principal do jogo. Registra as tarefas, carrega a fase pedida em D_00575A18 e roda um quadro
 * por volta ate D_003F7880 pedir a saida. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
asm(".extern D_003F6EA0, 4");
asm(".extern D_003F6EA4, 4");
asm(".extern D_003F6EA8, 4");
asm(".extern D_003F6EB0, 4");
asm(".extern D_003F6EBC, 4");
asm(".extern D_003F6EC0, 4");
asm(".extern D_003F6EC4, 4");
asm(".extern D_003F6ECC, 4");
asm(".extern D_003F6ED0, 4");
asm(".extern D_003F6ED8, 4");
asm(".extern D_003F6EDC, 4");
asm(".extern D_003F6EE8, 8");
asm(".extern D_003F6EF0, 8");
asm(".extern D_003F6EF8, 4");
asm(".extern D_003F6FE0, 4");

typedef struct { s8 pending; u8 pad1[8]; u8 name[9]; s8 f12; } Level;  /* fase pedida */
typedef struct { char *w[11]; } Names;
typedef struct { s32 f0; s32 data; } Entry;

extern Level D_00575A18;
extern Names D_003CA160;
extern s8 D_003F7D52, D_003F7374, D_003F789E, D_003F8534, D_003F7D90, D_003F78AC, D_003F7E90;
extern s32 D_003F736C, D_003F727C, D_003F7880, D_003F786C, D_003F85F8, D_003F8A10;
extern u32 D_003F7278;
extern struct { s32 a, b; } D_003FA990;
extern f32 D_003F6EE8[2], D_003F6EF0[2];
extern s32 D_003F6EA0, D_003F6EA4, D_003F6EA8, D_003F6EB0, D_003F6EBC, D_003F6EC0, D_003F6EC4, D_003F6ECC;
extern s32 D_003F6ED0, D_003F6ED8, D_003F6EDC, D_003F6EF8, D_003F6FE0;
extern s32 D_003F7370, D_003F7D5C, D_003F7604, D_003FAC48, D_003F7290, D_003FA97C, D_003F7334, D_003F72B4;
extern s32 D_003F78A0, D_003F78A8, D_003F7368;
extern void *D_003FABF8;
extern char D_003CA0A8[], D_003CA0B8[], D_003CA0D0[], D_003CA0E0[], D_003CA0F0[], D_003CA100[], D_003CA110[];
extern char D_003CA120[], D_003CA130[], D_003CA190[], D_003CA1A8[], D_003CA1D8[], D_003CA210[], D_003C9F10[];
extern char D_003F6F60[], D_003F6F68[], D_003F6F10[], D_003F6FC8[], D_003F6FD0[], D_003F6FD8[];

extern void task_runwater(void), task_gameSetObjectVis(void), task_plotroute(void), task_gameMiscSync(void), task_flashPlayerRun(void);
extern void task_flashPlayerDraw(void), task_pathFinding(void);
extern void task_add(void (*)(void), s32, char *, s32);
extern void FUN_00162070(void), FUN_001b3390(void), FUN_00172dc8(void), FUN_00119418(void), FUN_0010eed0(void);
extern void FUN_0019d3c0(s32, s32), FUN_0014f8d0(s32, s32), FUN_001c87a0(s32, s32);
extern s32 FUN_00119690(void), FUN_0014fd40(void), FUN_0019a250(void), FUN_001b3538(void), FUN_001b3530(void);
extern s32 FUN_001816d0(void), menu_movie_is_playing(void), frame_steps_due(void);
extern void FUN_00176d30(void), FUN_001a5e98(void), level_character_select(void), FUN_00176d40(void), core_start_new_world(void);
extern s32 debug_print(s32, char *, ...);
extern void FUN_00147c78(s32), FUN_00148cc0(s32), FUN_00147e28(char *, s32), FUN_00117148(void);
extern s32 level_script_threads_get(void);
extern void FUN_003812a8(s32), FUN_001816e8(void), FUN_001099e0(void *), FUN_001a2528(f32), FUN_001a2690(void);
extern void task_gameDrawWorld(void), FUN_00176878(s32), world_textures_stream(s32), texture_thread_switch(void), FUN_00148cc8(void);
extern void FUN_001816e0(s32, s32), FUN_001816d8(void), loading_thread_stop(void);
extern s32 lib_strcasecmp(void *, char *);
extern void FUN_001663b0(f32), FUN_001663b8(f32), FUN_0018afc0(void), FUN_0011a368(void);
extern void FUN_00145d20(s32, s32, s32, s32), FUN_00145d00(s32);
extern s32 FUN_00176b68(char *);
extern Entry *FUN_00175d30(s32, char *, s32);
extern void sprite_relocate_block(s32), FUN_001481d8(s32);
extern u32 FUN_00352f10(void), FUN_00352f80(void);
extern void FUN_00147c80(u32, s32), FUN_00175118(void), pad_read_all(void), core_run_steps(s32, s32);
extern void task_run_all(s32, s32), FUN_00115340(s32), FUN_00148108(s32), FUN_001a7138(void), FUN_00108930(void);
extern void display_end_frame(s32, s32), FUN_00117160(s32, s32), FUN_0031c410(s32), FUN_00160488(void);
extern void FUN_00175148(s32), FUN_00169b90(void);

#define T0_COUNT (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10000000) /* contador do timer 0 do EE */

#ifdef __mips__
#define TASKS_READY 0
#else
int port_tasks_ready; /* o port parte de um savestate: as tarefas já estão registradas e a fase, carregada */
#define TASKS_READY port_tasks_ready
#endif

static inline u32 read_count(void) { u32 v; EE_COUNT(v); return v; }
static inline u32 Rand(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline void LevelClear(Level *l) { l->name[0] = 0; l->f12 = 0; }

void core_main_loop(void) {
    if (!TASKS_READY) {
    D_003F736C = 0;
    if (D_003F7D52) {
        D_003F7278 = 0;
    } else {
        D_003F7278 = read_count();
        D_003F727C = read_count();
    }
    LevelClear(&D_00575A18);
    FUN_00162070();
    task_add(task_runwater, 0, D_003CA0A8, 2);
    FUN_001b3390();
    D_003F7880 = 0;
    D_003F7374 = 1;
    FUN_00172dc8();
    D_003F6EE8[1] = D_003F6EE8[0] = 1.0f;
    task_add(task_gameSetObjectVis, 0, D_003CA0B8, 0);
    task_add(task_plotroute, 1000, D_003CA0D0, 0);
    task_add(task_gameMiscSync, 1, D_003CA0E0, 0);
    task_add(task_flashPlayerRun, 998, D_003CA0F0, 0);
    task_add(task_flashPlayerDraw, 999, D_003CA100, 1);
    task_add(task_pathFinding, 1005, D_003CA110, 1);
    if (D_003FA990.a) {
        FUN_0019d3c0(D_003FA990.a, D_003FA990.b);
        D_003FA990.a = 0;
    }
    if (D_003F6EA0) {
        FUN_0014f8d0(D_003F6EA8 || D_003F6EA4, D_003F6EBC);
        D_003F6EBC = 0;
    }
    D_003F6EA8 = 0;
    }

    while (!D_003F7880) {
        s32 late;
        s32 i;
        s32 k;

        while (FUN_00119690()) FUN_00119418();
        if (D_003F7880) break;
        if (D_003F6EC0 && !FUN_0014fd40() && D_003F6EC4) FUN_0010eed0();
        if (D_003F6EDC > 0 && !D_003F786C && !D_003F789E && --D_003F6EDC == 1 && D_003F85F8 > 0)
            FUN_001c87a0((s32)Rand() % D_003F85F8, 0);

        if (D_00575A18.pending) {
            FUN_00176d30();
            FUN_001a5e98();
            level_character_select();
            FUN_00176d40();
            if (D_00575A18.pending) {
                f32 scale;
                s32 boss;
                s32 world;

                FUN_00176d30();
                D_003F736C = 0;
                D_003F8A10 = 0;
                debug_print(2, D_003CA120, &D_00575A18);
                if (!FUN_0019a250()) FUN_00147c78(8);
                core_start_new_world();
                FUN_00148cc0(0xFF);
                FUN_00147e28(D_003C9F10, 0x81C);
                FUN_00117148();
                FUN_003812a8(level_script_threads_get());
                FUN_00147e28(D_003C9F10, 0x825);
                if (D_003F7D52) FUN_001816e8();
                FUN_00148cc0(0xFFFF);
                while (D_003F6ECC) {
                    if (D_003FABF8) FUN_001099e0(D_003FABF8);
                    FUN_001a2528(0.2f);
                    FUN_001a2690();
                    task_gameDrawWorld();
                    FUN_00176878(0);
                    world_textures_stream(-1);
                    T0_COUNT = 0;
                    texture_thread_switch();
                    if (!FUN_001b3538()) D_003F6ECC--; else D_003F6ECC = 10;
                    late = D_003F7370 - D_003F6EF8;
                    if (late > 1500) {
                        debug_print(2, D_003CA130, late);
                        D_003F6ECC = 0;
                    }
                }
                FUN_00148cc8();
                FUN_00148cc8();
                FUN_00148cc0(0xFF00);
                FUN_00147e28(D_003C9F10, 0x855);
                if (D_003F7D52) {
                    s32 last;

                    FUN_001816e0(1, 0);
                    FUN_001816d8();
                    last = D_003F7370;
                    while (!FUN_001816d0()) {
                        if (D_003F7370 != last) {
                            last = D_003F7370;
                            FUN_001816e0(1, 1);
                        }
                        if (D_003F7D5C > 600) break;
                    }
                }
                loading_thread_stop();
                FUN_00176d40();
                if (lib_strcasecmp(D_00575A18.name, D_003F6F60) && lib_strcasecmp(D_00575A18.name, D_003F6F68)) FUN_001a5e98();
                scale = 1.0f;
                boss = lib_strcasecmp(D_00575A18.name, D_003F6F10) == 0;
                {
                    u8 key[4];
                    Names names;
                    Level *l = &D_00575A18;

                    key[0] = l->name[0];
                    key[1] = l->name[1];
                    key[2] = l->name[2];
                    key[3] = 0;
                    names = D_003CA160;
                    world = 11;
                    for (i = 0; i < 11; i++) {
                        if (!lib_strcasecmp(key, names.w[i])) {
                            world = i + 1;
                            break;
                        }
                    }
                }
                switch (D_003F7604) { /* dificuldade */
                case 1: scale = 0.75f; break;
                case 2: scale = 1.0f; break;
                case 3:
                    scale = 1.75f;
                    if (boss) scale = 1.5f;
                    break;
                case 4:
                    switch (world) {
                    case 1: case 2: scale = 8.0f; break;
                    case 3: case 4: scale = 7.0f; break;
                    case 5: scale = 6.5f; break;
                    case 6: case 7: scale = 5.5f; break;
                    case 8: scale = 5.0f; break;
                    case 9: scale = 4.5f; break;
                    case 10: scale = 4.0f; break;
                    case 11: scale = 3.2f; break;
                    }
                    break;
                case 5:
                    switch (world) {
                    case 1: scale = 32.0f; break;
                    case 2: case 3: scale = 30.0f; break;
                    case 4: scale = 28.0f; break;
                    case 5: scale = 26.0f; break;
                    case 6: case 7: scale = 24.0f; break;
                    case 8: scale = 20.0f; break;
                    case 9: scale = 18.0f; break;
                    case 10: scale = 15.0f; break;
                    case 11: scale = 13.0f; break;
                    }
                    break;
                }
                FUN_001663b0(scale);
                FUN_001663b8(scale);
                FUN_0018afc0();
                FUN_0011a368();
                if (!FUN_0014fd40()) FUN_00147c78(10);
                FUN_00145d20(-128, -128, -128, 0);
                if (!FUN_0014fd40()) D_003F8534 = 1;
                if (FUN_00176b68(D_003F6FC8)) {
                    Entry *e = FUN_00175d30(FUN_00176b68(D_003F6FC8), D_003F6FD0, 0);
                    s32 tex;

                    if (!e) e = FUN_00175d30(FUN_00176b68(D_003F6FC8), D_003F6FD8, 0);
                    tex = e->data;
                    sprite_relocate_block(tex);
                    FUN_001481d8(tex);
                }
                D_003F736C = 0;
                FUN_00147e28(D_003C9F10, 0x913);
                debug_print(2, D_003CA190, FUN_00352f10() >> 10, FUN_00352f80() >> 10);
                FUN_00148cc8();
            }
        }

        if (menu_movie_is_playing()) {
            FUN_00147c80(0, 0);
        } else {
            u32 color = 0x80000000;

            if (!D_003F789E && !D_003F6ECC && !D_003F6ED0 && !D_003FAC48) color = D_003F6EB0;
            FUN_00147c80(color, 0);
        }
        {
            u32 start;
            s32 n;

            FUN_00175118();
            start = T0_COUNT;
            n = frame_steps_due();
            if (n > 2) n = 2;
            if (D_003F7D52) {
                FUN_001816e0(0, 0);
            } else {
                pad_read_all();
                core_run_steps(n, 0);
            }
            D_003F7290 = T0_COUNT - start;
        }
        task_run_all(0, 1);

        if (D_003F6ED0) {
            D_003F8534 = 0;
            D_003F7D90 = 0;
            if (D_003FA97C) FUN_00115340(1);
            if (!FUN_001b3538()) {
                D_003F6ED0--;
                FUN_00145d00(0x40);
                if (!D_003F6ED0) {
                    if (!FUN_0014fd40()) {
                        D_003F8534 = 1;
                        D_003F7D90 = 1;
                    }
                    D_003FA97C = 0;
                }
            }
            late = D_003F7370 - D_003F6ED8;
            if (late > 1500) {
                debug_print(2, D_003CA1A8, late);
                D_003F6ED0 = 0;
                FUN_00145d00(0x40);
            }
        } else if (FUN_001b3530()) {
            if (D_003F6FE0++ > 20 && !D_003F7334) {
                debug_print(2, D_003CA1D8);
                FUN_00148108(1);
            }
        } else {
            D_003F6FE0 = 0;
        }
        FUN_001a7138();
        FUN_001a2690();
        FUN_00108930();
        FUN_00176878(0);
        world_textures_stream(-1);
        texture_thread_switch();
        if (D_003F6ECC) {
            if (!FUN_001b3538()) D_003F6ECC--; else D_003F6ECC = 10;
            late = D_003F7370 - D_003F6EF8;
            if (late > 1500) {
                debug_print(2, D_003CA210, late);
                D_003F6ECC = 0;
            }
            if (D_003F7370 > 2) {
                FUN_0011a368();
                if (!D_003F6ECC) {
                    FUN_00145d20(-128, -128, -128, 0);
                    D_003F72B4 = 0;
                }
            }
        }
        display_end_frame(0, FUN_0014fd40() ^ 1);
        for (k = 0; k < 2; k++) {
            if (D_003F6EE8[k] > 1.0f) D_003F6EE8[k] = (D_003F6EE8[k] - 1.0f) * 0.8f + 1.0f;
            if (D_003F6EF0[k] < 1.0f) {
                D_003F6EF0[k] += 0.12f;
                if (D_003F6EF0[k] > 1.0f) D_003F6EF0[k] = 1.0f;
            }
        }
    }

    D_003F6EA0 = 1;
    D_003F6EA8 = D_003F7880 == 0x65;
    if (!D_003F6EA8) FUN_00117160(10, 1);
    FUN_0031c410(4);
    D_003F78A0 = 0;
    D_003F78A8 = 0;
    D_003F78AC = 0;
    FUN_00160488();
    FUN_00175148(10);
    FUN_00169b90();
    D_003F7E90 = 0;
    D_003F786C = 0;
    D_003F7368 = 0;
}
