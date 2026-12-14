/*
 * Struct do jogador: dois elementos de 0xB8 bytes a partir de D_006C2D60.
 *
 * Níveis: [D] visto em execução (docs/ram/RELATORIO_mapeamento_2026-12-08.md e complemento);
 * [C] lido no asm ou num .c casado; [H] hipótese. Os NOMES são todos hipóteses; o nível diz
 * respeito ao deslocamento e ao uso. Divergências entre mapa e código: docs/ram/README.md.
 * Este header não declara D_006C2D60 (known_functions.h já tem uma declaração gerada).
 */
#ifndef JLH_STRUCTS_PLAYER_H
#define JLH_STRUCTS_PLAYER_H

#include "../common.h"

#define JLH_PLAYER_COUNT 2    /* [C] 0x1C2BA0 inicia os elementos 0 e 1 */
#define JLH_SUPER_METER_MAX 100 /* [C] 0x1C4C88 limita a barra a 100 */

/*
 * Ids de herói (Player.hero_id). [C] a tabela de nomes de voz D_003A68A8, indexada por este
 * campo em FUN_001c87a0, segue a mesma ordem (7 e 8 usam o mesmo prefixo). Ela tem mais duas
 * entradas (13 e 14), que o mapeamento não identifica e que ficam fora daqui.
 */
typedef enum JlhHeroId {
    JLH_HERO_SUPERMAN = 0,
    JLH_HERO_MARTIAN_MANHUNTER = 1,
    JLH_HERO_BATMAN = 2,
    JLH_HERO_WONDER_WOMAN = 3,
    JLH_HERO_FLASH = 4,
    JLH_HERO_GREEN_LANTERN_JOHN_STEWART = 5,
    JLH_HERO_ZATANNA = 6,
    JLH_HERO_GREEN_LANTERN_KYLE_RAYNER = 7,
    JLH_HERO_GREEN_LANTERN_HAL_JORDAN = 8,
    JLH_HERO_GREEN_ARROW = 9,
    JLH_HERO_AQUAMAN = 10,
    JLH_HERO_HAWKGIRL = 11,
    JLH_HERO_HUNTRESS = 12
} JlhHeroId;

/* Par de 8 bytes; FUN_001cd0c0 conta os que têm `value > 0`. Significado desconhecido. */
typedef struct PlayerSlot8C {
    s32 value; /* [C] */
    u32 unk04;
} PlayerSlot8C;

typedef struct Player {
    s32 hero_id;              /* 0x00 [C,D] JlhHeroId; -1 depois de 0x1C2BA0 */
    u8 level;                 /* 0x04 [H] mapa externo; 0x1C2BA0 grava 1 */
    u8 level_copy;            /* 0x05 [H] */
    s8 super_meter;           /* 0x06 [C,D] 0 a 100 */
    u8 super_flash_timer;     /* 0x07 [H] 0x1C4C88 grava 0x12 ao cruzar um segmento */
    u8 super_flash_value;     /* 0x08 [H] idem, com um byte da tabela D_003F8840 */
    s8 spawn_flag;            /* 0x09 [C] se != 0, 0x1C0D30 cria o ator na ação 8 e zera; papel [H] */
    u8 unk0A[0x02];
    f32 health;               /* 0x0C [C,D] */
    f32 max_health;           /* 0x10 [C,D] */
    f32 health_before_damage; /* 0x14 [C] gravada por 0x1C4690; ver divergência */
    f32 damage_reserve;       /* 0x18 [C,D] último dano, devolvido aos poucos */
    u8 unk1C[0x44 - 0x1C];
    f32 energy;               /* 0x44 [C,D] */
    f32 max_energy;           /* 0x48 [C,D] */
    f32 energy_reserve;       /* 0x4C [C] energia a devolver (0x12E6D8) */
    u8 unk50[0x6C - 0x50];
    u32 actor;                /* 0x6C [C,D] ponteiro: HeroActor * */
    u32 ai;                   /* 0x70 [C] ponteiro para objeto de IA; 0 = sem IA (0x1CCCA8) */
    u8 unk74[0x7C - 0x74];
    u8 flags_7c;              /* 0x7C [C] FUN_001030c0 testa os 5 bits baixos */
    u8 unk7D[0x88 - 0x7D];
    s8 timer_88;              /* 0x88 [C] 0x1C2160 decrementa até 0 */
    u8 unk89[0x8C - 0x89];
    PlayerSlot8C slots_8c[5]; /* 0x8C [C] */
    s32 field_b4;             /* 0xB4 [C] gravado por FUN_001cd4b0 */
} Player;

JLH_ASSERT_SIZE(PlayerSlot8C, 0x08);
JLH_ASSERT_OFFSET(Player, hero_id, 0x00);
JLH_ASSERT_OFFSET(Player, level, 0x04);
JLH_ASSERT_OFFSET(Player, super_meter, 0x06);
JLH_ASSERT_OFFSET(Player, spawn_flag, 0x09);
JLH_ASSERT_OFFSET(Player, health, 0x0C);
JLH_ASSERT_OFFSET(Player, max_health, 0x10);
JLH_ASSERT_OFFSET(Player, health_before_damage, 0x14);
JLH_ASSERT_OFFSET(Player, damage_reserve, 0x18);
JLH_ASSERT_OFFSET(Player, energy, 0x44);
JLH_ASSERT_OFFSET(Player, max_energy, 0x48);
JLH_ASSERT_OFFSET(Player, energy_reserve, 0x4C);
JLH_ASSERT_OFFSET(Player, actor, 0x6C);
JLH_ASSERT_OFFSET(Player, ai, 0x70);
JLH_ASSERT_OFFSET(Player, flags_7c, 0x7C);
JLH_ASSERT_OFFSET(Player, timer_88, 0x88);
JLH_ASSERT_OFFSET(Player, slots_8c, 0x8C);
JLH_ASSERT_OFFSET(Player, field_b4, 0xB4);
JLH_ASSERT_SIZE(Player, 0xB8);

#endif /* JLH_STRUCTS_PLAYER_H */
