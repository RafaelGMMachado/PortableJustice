// Com a história terminada (o save fica marcado, e a marca continua no Continued Play): todas as escolhas de equipe aceitam qualquer herói, as fases de dupla fixa
// passam a ter escolha, e a pausa oferece a lista de fases (menus.cpp). Antes disso, tudo é como no original.
#include "../../decomp/include/function_names.h"
#include "../../decomp/include/common.h"
#define FUN_00165ec8 port_level_team
#include "../../decomp/src/FUN_00165ec8.c"
#undef FUN_00165ec8

typedef struct { char name[16]; s8 empty; u8 p11[5]; s8 won; u8 p17[0x1D]; } SavedGame;
extern SavedGame D_006D05A0[6];
extern char D_00575A21[];  // a fase em que se está
extern s32 lib_strncmp(const char *a, const char *b, u32 count);
extern u32 lib_strlen(const char *text);
extern void FUN_003303e8(s32 row);  // sai do menu para a fase desta linha da tabela
extern char D_003EE3A0[0x20];  // a frase da escolha, nas fases sem uma
extern s32 D_004BFEC0[3][8];   // as equipes escolhidas; as fases de um episódio podem usar a segunda ou a terceira
extern s32 FUN_0019a030(void);  // o lugar do save em uso, ou -1

static const char kLevels[] = "~~Levels";

s32 port_free_play(void)
{
    const s32 slot = FUN_0019a030();

    return slot >= 0 && slot < 6 && !D_006D05A0[slot].empty && D_006D05A0[slot].won;
}

static s32 starts_with(const char *text, const char *start) { return lib_strncmp(text, start, lib_strlen(start)) == 0; }

static s32 level_has(const char *level, const char *column)
{
    Str a, b, c;
    Obj *o = datamgr();
    VEnt *e = &o->vt[15];

    str_init(&a, kLevels);
    str_init(&b, level);
    str_init(&c, column);
    return e->fn((char *)o + e->delta, &a, &b, &c) != 0;
}

// Sem a história terminada nem se consulta a tabela: a consulta ocupa memória do jogo.
// A dupla desta fase deixou de ser fixa? No episódio 7 e na E11L3 se voa o tempo todo, e o 7 se joga entre fases das equipes do 6: ficam como são.
s32 port_free_level(const char *level)
{
    return port_free_play() && !starts_with(level, "e7") && lib_strcmp(level, "e11l3") != 0 && level_has(level, "Player1");
}

static s32 picked_level;  // veio da lista de fases: escolhe-se a dupla mesmo no meio do episódio

// Onde o original troca de dupla.
static s32 new_team(const char *level)
{
    static const char *const kFirst[] = {"e1l1a", "e2l1", "e3l1", "e4l1", "e5l1", "e10l1", "e10l2", "e10l5"};
    u32 i;

    for (i = 0; i < sizeof kFirst / sizeof *kFirst; i++)
        if (lib_strcmp(level, kFirst[i]) == 0)
            return 1;
    return picked_level;
}

// No lugar de FUN_00165ec8; quem chama é achievement_hooks.cpp, que entra na frente dela.
s32 port_choose_team(void)
{
    const s32 chosen = lib_strcmp(D_00575A21, "charsel") == 0;
    // No meio de um episódio com equipes, quem veio da lista ainda não montou nenhuma.
    const s32 middle = picked_level && D_00575A18[0] && port_free_play() && level_has(D_00575A18, "teamID") && !level_has(D_00575A18, "charSel");
    char name[16];
    s32 shown, i;

    if (middle && chosen)
        for (i = 0; i < 8; i++)
            D_004BFEC0[1][i] = D_004BFEC0[2][i] = D_004BFEC0[0][i];

    if (!D_00575A18[0] || FUN_0019a250() != 0 || chosen || !(middle || (port_free_level(D_00575A18) && new_team(D_00575A18)))
        || (lib_strcmp(D_00575A18, D_00575A21) == 0 && !D_003F75C8 && !picked_level)) {
        shown = port_level_team();
        if (D_00575A18[0] && lib_strcmp(D_00575A18, "charsel") != 0)  // a tela de escolha também passa por aqui, como uma fase
            picked_level = 0;
        return shown;
    }
    lib_strcpy(name, D_00575A18);
    lib_strcpy(D_003EE3A0, "~~U:uistrings,gs53b");  // "Select Heroes", nos cinco idiomas, onde o jogo diria "TODO - Need Mission Objective"
    D_00575A18[0] = 0;
    FUN_00160d30(1, 2, name, 0, 0, 0);
    D_003F75C8 = 0;  // picked_level ainda vale na volta da escolha
    return 1;
}

// Os heróis que uma escolha não aceita: os que a história põe em outro lugar ficam livres; os que não voam, não.
const char *port_banned(const char *level, const char *banned)
{
    if (!port_free_play() || starts_with(level, "ebonus"))
        return banned;
    return lib_strcmp(level, "pspe11") == 0 ? "bm,ga,fl,am,hu,bc" : 0;
}

// A lista de fases, na ordem da tabela; os desafios ficam de fora.
s32 port_level_count(void)
{
    Str a;
    Obj *o = datamgr();
    VEnt *e = &o->vt[20];

    str_init(&a, kLevels);
    return ((s32 (*)(void *, Str *))e->fn)((char *)o + e->delta, &a);
}

const char *port_level_name(s32 index)
{
    Str a;
    Obj *o = datamgr();
    VEnt *e = &o->vt[24];
    const char *name;

    str_init(&a, kLevels);
    name = ((const char *(*)(void *, Str *, s32))e->fn)((char *)o + e->delta, &a, index);
    return starts_with(name, "ebonus") ? 0 : name;
}

const char *port_level_title(const char *level)
{
    Str a, b, c;

    return level_has(level, "longName") ? (const char *)get(&a, &b, &c, kLevels, level, "longName") : level;
}

void port_pick_level(s32 index)
{
    picked_level = 1;
    D_003F75C8 = 1;  // a marca do jogo para "não foi terminando a fase": as conquistas também a olham
    FUN_003303e8(index);
}
