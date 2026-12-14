/*
 * Ator do herói (classe 0x3B67D8), apontado por Player.actor. O parceiro da IA usa os mesmos
 * campos. Só vale para o herói: outras classes de ator têm outro conteúdo.
 *
 * Níveis: [D] visto em execução; [C] lido no asm ou num .c casado; [H] hipótese. Os NOMES são
 * hipóteses. O tamanho do objeto é desconhecido (sem JLH_ASSERT_SIZE; não use sizeof para
 * alocar nem para indexar). Divergências entre mapa e código: docs/ram/README.md.
 */
#ifndef JLH_STRUCTS_HERO_ACTOR_H
#define JLH_STRUCTS_HERO_ACTOR_H

#include "../common.h"

#define JLH_HERO_STATE_COUNT 19 /* [C] 0x1C0D30 inicia os objetos de estado 0 a 18 */

/* Botão do último poder (HeroActor.last_power). [D] */
typedef enum JlhPowerButton {
    JLH_POWER_NONE = -1, /* visto nas primeiras amostras */
    JLH_POWER_CROSS = 0,
    JLH_POWER_CIRCLE = 1,
    JLH_POWER_TRIANGLE = 2,
    JLH_POWER_SQUARE = 3,
    JLH_POWER_R1 = 4
} JlhPowerButton;

/* Valores conhecidos de HeroActor.action; há outros. */
typedef enum JlhHeroAction {
    JLH_ACTION_DOWN = 0x0C,       /* [D] caído, vida 0; [C] 0x12E6D8 não regenera */
    JLH_ACTION_USING_POWER = 0x11 /* [C,D] não regenera energia */
} JlhHeroAction;

typedef struct HeroActor {
    u32 vtable;                 /* 0x000 [C] ponteiro: tabela virtual */
    u8 unk004[0x2C - 0x04];
    u32 type_name;              /* 0x02C [H] ponteiro: char * (layout genérico de ator) */
    u8 unk030[0x38 - 0x30];
    f32 pos_x;                  /* 0x038 [D] */
    f32 pos_y;                  /* 0x03C [D] */
    f32 pos_z;                  /* 0x040 [H] altura */
    u8 unk044[0x50 - 0x44];
    u64 flags;                  /* 0x050 [C] 64 bits: FUN_00188fc8 lê com `ld` */
    u8 unk058[0x1E0 - 0x58];
    f32 health_copy;            /* 0x1E0 [C,D] cópia de Player.health (0x1C23E8) */
    u8 unk1E4[0x214 - 0x1E4];
    f32 vel_x;                  /* 0x214 [C,D] unidades/s */
    f32 vel_y;                  /* 0x218 [C,D] */
    u8 unk21C[0x368 - 0x21C];
    s32 player;                 /* 0x368 [C] índice em D_006C2D60 */
    u8 unk36C[0x3C4 - 0x36C];
    s16 health_regen_timer;     /* 0x3C4 [C] conta em 0x12E6D8, zerado pelo dano; papel [H] */
    u8 unk3C6[0x3C8 - 0x3C6];
    s16 super_drain_timer;      /* 0x3C8 [C] */
    u8 unk3CA[0x3CC - 0x3CA];
    u32 super_full;             /* 0x3CC [C] */
    u8 unk3D0[0x3D2 - 0x3D0];
    s16 low_health_voice_timer; /* 0x3D2 [C] 0x1C4690 grava 0xE10; papel [H] */
    s16 voice_cooldown;         /* 0x3D4 [C] FUN_001c87a0 */
    s16 voice_last_event;       /* 0x3D6 [C] FUN_001c87a0 */
    s16 damage_timer;           /* 0x3D8 [C] 0x1C4690 grava 30; papel [H] */
    u8 unk3DA[0x407 - 0x3DA];
    u8 flags_407;               /* 0x407 [C] bit 0 testado em FUN_001cd760 */
    u8 unk408[0x708 - 0x408];
    s32 last_power;             /* 0x708 [D] JlhPowerButton; sem acesso estático identificado */
    u8 unk70C[0x72C - 0x70C];
    u32 states[JLH_HERO_STATE_COUNT]; /* 0x72C [C] ponteiros de objetos de estado, por ação */
    u8 unk778[0x784 - 0x778];
    s32 action;                 /* 0x784 [C,D] JlhHeroAction */
    s32 previous_action;        /* 0x788 [C] -1 na criação */
    s32 next_action;            /* 0x78C [C] ação pedida; -1 = nenhuma (0x1C2160) */
    u8 unk790[0x7A4 - 0x790];
    u8 holding_object;          /* 0x7A4 [H] largura é hipótese */
} HeroActor;

JLH_ASSERT_OFFSET(HeroActor, type_name, 0x02C);
JLH_ASSERT_OFFSET(HeroActor, pos_x, 0x038);
JLH_ASSERT_OFFSET(HeroActor, pos_y, 0x03C);
JLH_ASSERT_OFFSET(HeroActor, pos_z, 0x040);
JLH_ASSERT_OFFSET(HeroActor, flags, 0x050);
JLH_ASSERT_OFFSET(HeroActor, health_copy, 0x1E0);
JLH_ASSERT_OFFSET(HeroActor, vel_x, 0x214);
JLH_ASSERT_OFFSET(HeroActor, vel_y, 0x218);
JLH_ASSERT_OFFSET(HeroActor, player, 0x368);
JLH_ASSERT_OFFSET(HeroActor, health_regen_timer, 0x3C4);
JLH_ASSERT_OFFSET(HeroActor, super_drain_timer, 0x3C8);
JLH_ASSERT_OFFSET(HeroActor, super_full, 0x3CC);
JLH_ASSERT_OFFSET(HeroActor, low_health_voice_timer, 0x3D2);
JLH_ASSERT_OFFSET(HeroActor, voice_cooldown, 0x3D4);
JLH_ASSERT_OFFSET(HeroActor, voice_last_event, 0x3D6);
JLH_ASSERT_OFFSET(HeroActor, damage_timer, 0x3D8);
JLH_ASSERT_OFFSET(HeroActor, flags_407, 0x407);
JLH_ASSERT_OFFSET(HeroActor, last_power, 0x708);
JLH_ASSERT_OFFSET(HeroActor, states, 0x72C);
JLH_ASSERT_OFFSET(HeroActor, action, 0x784);
JLH_ASSERT_OFFSET(HeroActor, previous_action, 0x788);
JLH_ASSERT_OFFSET(HeroActor, next_action, 0x78C);
JLH_ASSERT_OFFSET(HeroActor, holding_object, 0x7A4);

#endif /* JLH_STRUCTS_HERO_ACTOR_H */
