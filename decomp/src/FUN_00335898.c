/* Responde aos comandos "get" da interface (filmes Flash): compara o nome do comando e grava as variáveis e os
 * textos do filme `self`. Nomes e papéis são hipóteses; os textos vêm dos próprios dados. */
#include "../include/function_names.h"
#include "../include/common.h"

/* tamanhos conhecidos: o montador usa gp nesses dois */
asm(".extern D_003FA224, 4");
asm(".extern D_003FA430, 5");

typedef struct { s16 delta; s16 index; void *fn; } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct { u16 id; s16 count; } Boost;

/* jogo salvo (0x34 bytes) */
typedef struct {
    char name[0x10];
    s8 f10;
    s8 hero[2];
    s8 difficulty;
    s8 f14;
    s8 won;
    u8 pad16[0x34 - 0x16];
} Save;

/* herói em jogo (0xB8 bytes) */
typedef struct {
    s32 id;
    s8 level;
    u8 pad05[7];
    f32 health;
    f32 maxHealth;
    u8 pad14[0x30];
    f32 energy;
    f32 maxEnergy;
    u8 pad4C[0x20];
    void *actor;
    u8 pad70[0xB8 - 0x70];
} Slot;

/* dados do herói (0x78 bytes) */
typedef struct {
    u8 unlocked;
    u8 pad01[2];
    s8 level;
    u8 pad04[0xC];
    f32 exp;
    u8 pad14[0x78 - 0x14];
} Hero;

typedef struct {
    u8 pad00[0x84];
    struct Clip *parent;
} Movie;
struct Clip { u8 pad00[0xC0]; char *name; };

extern Obj *D_003F7540; /* banco de dados */
extern Obj *D_003F81D0; /* textos localizados */
extern Save D_006D05A0[];
extern Slot D_006C2D60[];
extern Slot D_006C2CA8[]; /* D_006C2D60 - 1 */
extern Hero D_003A5CE0[];
extern char *D_003A5390[];
extern char *D_003A6868[];
extern char *D_003FA1E8;
extern char D_006D5650[];
extern char D_00575A21[];
extern u8 D_004C0120[];
extern s32 D_003FABF0, D_003FABF4, D_003FABCC, D_003F8058, D_003FA174, D_003FA224, D_003FA1A8, D_003FA9A4, D_003F7DF8;
extern void *D_003FABF8;
extern s8 D_003FBF4A, D_003FA818;
extern f32 D_003F72C8, D_003F7F80, D_003F860C;

typedef struct { char *s[6]; } Names6;
extern Names6 D_003EE4C8;

extern const char D_003EE120[]; /* "~~Levels" */
extern const char D_003EE130[]; /* "GAME_DATA" */
extern const char D_003EE140[]; /* "numPlayers" */
extern const char D_003EE150[]; /* "numPlayersAlive" */
extern const char D_003EE160[]; /* "numBuyItems" */
extern const char D_003EE170[]; /* "curMission" */
extern const char D_003EE180[]; /* "p%dcredits" */
extern const char D_003EE190[]; /* "p%dskillCount" */
extern const char D_003EE1A0[]; /* "p%dpower%dname" */
extern const char D_003EE1B0[]; /* "p%dlevelpower%d" */
extern const char D_003EE1C0[]; /* "p%dpower%dboost%d" */
extern const char D_003EE1D8[]; /* "activePlayer" */
extern const char D_003EE1E8[]; /* "BOOST_INVENTORY" */
extern const char D_003EE1F8[]; /* "efficiency" */
extern const char D_003EE208[]; /* "duration" */
extern const char D_003EE218[]; /* "invboost%d" */
extern const char D_003EE228[]; /* "collectCount" */
extern const char D_003EE238[]; /* "CHALLENGE_MISSIONS" */
extern const char D_003EE250[]; /* "mission%d" */
extern const char D_003EE260[] __attribute__((aligned(8))); /* "~~U:uistrings," */
extern const char D_003EE270[]; /* "CHARS_LOCKED" */
extern const char D_003EE280[]; /* "locked%d" */
extern const char D_003EE290[]; /* "costumes%d" */
extern const char D_003EE2A0[]; /* "CONT_COUNT" */
extern const char D_003EE2B0[]; /* "contCount" */
extern const char D_003EE2C0[]; /* "CUR_COSTUME" */
extern const char D_003EE2D0[]; /* "curCostume" */
extern const char D_003EE2E0[]; /* "CURRENT_GAME" */
extern const char D_003EE2F0[]; /* "CUTSCENES" */
extern const char D_003EE300[]; /* "~~U:uistrings" */
extern const char D_003EE310[]; /* "DEVICE_COUNT" */
extern const char D_003EE320[]; /* "deviceCount" */
extern const char D_003EE330[]; /* "NUM_LEVELS" */
extern const char D_003EE340[]; /* "curLevel" */
extern const char D_003EE350[]; /* "LEVEL_NAMES" */
extern const char D_003EE360[]; /* "longName" */
extern const char D_003EE370[]; /* "MISSION_OBJECTIVE" */
extern const char D_003EE388[] __attribute__((aligned(8))); /* "~~U:missionstrings," */
extern const char D_003EE3A0[]; /* "TODO - Need Mission Objective" */
extern const char D_003EE3C0[]; /* "NUM_CHARS" */
extern const char D_003EE3D0[]; /* "maxSelected0" */
extern const char D_003EE3E0[]; /* "maxSelected1" */
extern const char D_003EE3F0[]; /* "brightness" */
extern const char D_003EE400[]; /* "musicVolume" */
extern const char D_003EE410[]; /* "sfxVolume" */
extern const char D_003EE420[]; /* "expSplit" */
extern const char D_003EE430[]; /* "damageDisplayOn" */
extern const char D_003EE440[]; /* "padVibration" */
extern const char D_003EE450[]; /* "Parent movie clip = %s\n" */
extern const char D_003EE468[]; /* "PLATFORM" */
extern const char D_003EE478[]; /* "platform" */
extern const char D_003EE488[]; /* "PLAYERNM" */
extern const char D_003EE498[]; /* "playerNm%d" */
extern const char D_003EE4A8[]; /* "SAVED_GAME" */
extern const char D_003EE4B8[]; /* "???? & ????" */
extern const char D_003EE4E0[]; /* "SAVED_GAME_DETAILS" */
extern const char D_003EE4F8[]; /* "levelName = %s\n" */
extern const char D_003EE508[]; /* "SAVED_GAMES" */
extern const char D_003EE518[]; /* "expLevelNum" */
extern const char D_003EE528[]; /* "expPointsNum" */
extern const char D_003EE538[]; /* "expRequiredNum" */
extern const char D_003EE548[]; /* "healthNum" */
extern const char D_003EE558[]; /* "energyNum" */
extern const char D_003EE568[]; /* "~~U:biostrings" */
extern const char D_003EE578[]; /* "numTeams" */
extern const char D_003FA258[]; /* "%d" */
extern const char D_003FA2A8[]; /* " " */
extern const char D_003FA308[]; /* "EPISODE" */
extern const char D_003FA310[]; /* "episode" */
extern const char D_003FA318[]; /* "p%dchar" */
extern const char D_003FA320[]; /* "Name" */
extern const char D_003FA328[]; /* "gs2%db" */
extern const char D_003FA330[]; /* "luck" */
extern const char D_003FA338[]; /* "speed" */
extern const char D_003FA340[]; /* "range" */
extern const char D_003FA348[]; /* "damage" */
extern const char D_003FA350[]; /* "0" */
extern const char D_003FA358[]; /* "name" */
extern const char D_003FA360[] __attribute__((aligned(8))); /* "1" */
extern const char D_003FA368[]; /* "CHEATS" */
extern const char D_003FA370[]; /* "cheat0" */
extern const char D_003FA378[]; /* "cheat1" */
extern const char D_003FA380[]; /* "cheat2" */
extern const char D_003FA388[]; /* "cheat3" */
extern const char D_003FA390[]; /* "cheat4" */
extern const char D_003FA398[]; /* "cheat7" */
extern const char D_003FA3A0[] __attribute__((aligned(8))); /* "4" */
extern const char D_003FA3A8[]; /* "curGame" */
extern const char D_003FA3B0[]; /* "m%d" */
extern const char D_003FA3B8[]; /* "text" */
extern const char D_003FA3C0[]; /* "nLevels" */
extern const char D_003FA3C8[]; /* "t%d" */
extern const char D_003FA3D0[]; /* " - " */
extern const char D_003FA3D8[]; /* "Msg" */
extern const char D_003FA3E0[]; /* "MODE" */
extern const char D_003FA3E8[]; /* "mode" */
extern const char D_003FA3F0[]; /* "OPTIONS" */
extern const char D_003FA3F8[]; /* "PARENT" */
extern const char D_003FA400[]; /* "2" */
extern const char D_003FA408[]; /* "highdef" */
extern const char D_003FA410[]; /* "PLAYERS" */
extern const char D_003FA418[]; /* "bCheat" */
extern const char D_003FA420[]; /* "empty" */
extern const char D_003FA428[]; /* "heading" */
extern const char D_003FA430[]; /* "????" */
extern const char D_003FA438[]; /* "line1" */
extern const char D_003FA440[]; /* "line2" */
extern const char D_003FA448[]; /* "corrupt" */
extern const char D_003FA450[]; /* "gs168c" */
extern const char D_003FA458[]; /* " %d" */
extern const char D_003FA460[]; /* "gs190a" */
extern const char D_003FA468[]; /* "hero%d" */
extern const char D_003FA470[]; /* "gs2%da" */
extern const char D_003FA478[]; /* " & " */
extern const char D_003FA4B0[]; /* "gs178" */
extern const char D_003FA4B8[]; /* "name%d" */
extern const char D_003FA4C0[]; /* "gs168" */
extern const char D_003FA4C8[]; /* "gs168f" */
extern const char D_003FA4D0[]; /* "gameWon" */
extern const char D_003FA4D8[]; /* "STATS" */
extern const char D_003FA4E0[]; /* "%d / %d" */
extern const char D_003FA4E8[]; /* "_bio" */
extern const char D_003FA4F0[]; /* "bio" */
extern const char D_003FA4F8[]; /* "TEAMS" */

extern s32 lib_strcmp(const char *, const char *);           /* strcmp */
extern s32 lib_strcasecmp(const char *, const char *);           /* strcasecmp */
extern s32 lib_strncmp(const char *, const char *, u32);      /* strncmp */
extern s32 lib_sprintf(char *, const char *, ...);            /* sprintf */
extern char *lib_strcpy(char *, const char *);               /* strcpy */
extern char *lib_strcat(char *, const char *);               /* strcat */
extern u32 lib_strlen(const char *);                         /* strlen */
extern s32 lib_atoi(const char *);                         /* atoi */
extern void debug_print(s32, const char *, ...);              /* log */
extern void flash_set_variable(void *, const char *, const char *, s32); /* grava a variável */
extern void FUN_00331e50(void *, const char *, const char *);  /* grava o texto */
extern void FUN_00331ef0(void *, const char *, u16 *);         /* grava o texto em 16 bits */
extern void *FUN_00331ad0(void *, const char *, s32);          /* procura o filho */
extern void FUN_001485d0(u16 *, u16 *);
extern void FUN_00148600(u16 *, const char *);
extern void FUN_001486b0(u16 *, u16 *);
extern void FUN_00148708(u16 *, const char *);
extern void gads_manager_create(void);
extern void string_manager_create(void);
extern Key *string_key_make(Key *, const char *);
extern s32 FUN_00335778(char *);
extern s32 FUN_001105a0(void);
extern s32 FUN_001105c0(s32);
extern s32 FUN_00110560(void);
extern char *FUN_00110580(void);
extern s32 FUN_00110340(void);
extern signed char player_pad_index(s32);
extern s32 FUN_001ccca8(s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_001aa800(s32);
extern s32 FUN_001cd0c0(Slot *);
extern s32 FUN_001aa6a8(s32, s32);
extern void FUN_001aa650(char *, s32, s32, s32);
extern s32 FUN_001acaf0(s32, s32, s32);
extern s32 FUN_001719b8(Boost *);
extern char *FUN_00171a88(s32);
extern s32 FUN_001c01b0(s32);
extern s32 FUN_001c0210(s32);
extern s32 FUN_00111718(void *), FUN_00111728(void *), FUN_001116f0(void *), FUN_00111750(void *);
extern s32 FUN_0010a648(void *);
extern s32 FUN_0018a808(void);
extern s32 FUN_001198b0(void);
extern f32 FUN_00166340(void);
extern s32 FUN_0019a390(void);
extern s32 FUN_0019be28(void);
extern void FUN_00119820(void);
extern f32 FUN_001abd20(s32);

static inline Obj *bank(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

/* O C++ original tinha métodos inline; em C, só a macro deixa os textos constantes no lugar certo. */
#define BANK_CALL1(T, slot, k0, table, ...) ({                   \
        Obj *o_ = bank();                                        \
        VEnt *e_ = &o_->vt[slot];                                \
        void *self_ = (char *)o_ + e_->delta;                    \
        FUN_001a74d8(&k0, table);                                \
        ((T)e_->fn)(self_, &k0 __VA_ARGS__);                     \
    })
#define BANK_CALL3(T, slot, k0, k1, k2, table, name, field) ({   \
        Obj *o_ = bank();                                        \
        VEnt *e_ = &o_->vt[slot];                                \
        void *self_ = (char *)o_ + e_->delta;                    \
        FUN_001a74d8(&k0, table);                               \
        FUN_001a74d8(&k1, name);                                \
        FUN_001a74d8(&k2, field);                               \
        ((T)e_->fn)(self_, &k0, &k1, &k2);                    \
    })
#define COMMA ,
typedef s32 (*CountFn)(void *, Key *);
typedef char *(*NameFn)(void *, Key *, s32);
typedef char *(*TextFn)(void *, Key *, Key *, Key *);
typedef s32 (*HasFn)(void *, Key *, Key *, Key *);
#define bank_count(k, table) BANK_CALL1(CountFn, 20, k, table, )
#define bank_name(k, table, i) BANK_CALL1(NameFn, 24, k, table, COMMA i)
#define bank_has(k0, k1, k2, table, name, field) BANK_CALL3(HasFn, 15, k0, k1, k2, table, name, field)

typedef u16 *(*LocFn)(void *, const char *, const char *);
#define loc(key, table) ({                                                                  \
        Obj *t_;                                                                            \
        if (D_003F81D0 == 0)                                                                \
            FUN_001aa2a0();                                                                 \
        t_ = D_003F81D0;                                                                    \
        ((LocFn)t_->vt[3].fn)((char *)t_ + t_->vt[3].delta, key, table);                    \
    })

static inline char *bank_text(Key *k0, Key *k1, Key *k2, const char *table, const char *name, const char *field)
{
    Obj *o = bank();
    VEnt *e = &o->vt[12];
    void *self = (char *)o + e->delta;

    string_key_make(k0, table);
    string_key_make(k1, name);
    string_key_make(k2, field);
    return ((TextFn)e->fn)(self, k0, k1, k2);
}

/* Linha i de uma tabela de nomes: o acesso direto seria reduzido pelo laço (o original calcula a cada volta). */
static inline u16 *row32(u16 (*names)[32], s32 i)
{
    return names[i];
}

static inline u16 *row64(u16 (*names)[64], s32 i)
{
    return names[i];
}

static inline s32 is_one(s32 x)
{
    return x == 1;
}

static inline s32 hero_unlocked(s32 i)
{
    return D_003A5CE0[i].unlocked == 1;
}

/* Variáveis de bloco: o g++ reaproveita o mesmo trecho da pilha entre os ramos; em C, a union faz esse papel. */
typedef union {
    char power[16];
    Key k[3];
    u16 empty[8];
    struct {
        Key unused;
        Boost boosts[32];
    } inv;
    struct {
        u16 title[32];
        char chapter[16];
        char key[16];
        Names6 levels;
        u8 unused[0x18];
        u16 heroes[2][32];
        u16 line1[64];
        u16 line2[64];
    } saved;
    struct {
        Key unused0;
        char key[16];
        u16 heroes[2][64];
        u16 line1[64];
        u16 unused1[64];
        Names6 levels;
        u8 unused2[8];
        Key k[3];
        Key unused3[2];
        u16 line2[64];
        u16 unused4[64];
    } details;
} Scratch;

#define IS(s) (FUN_00374f74(cmd, s) == 0)
#define PERCENT(x) ((s32)((x) * 100.0f + 0.5f))
#define ROUND(x) ((s32)((x) + 0.5f))

void flash_command_get(Movie *self, const char *cmd, char *arg, s32 v)
{
    char num[16];
    char name[64];
    char buf[16];
    Scratch u;

    if (IS(D_003FA308)) {
        lib_sprintf(buf, D_003FA258, FUN_001105a0());
        flash_set_variable(self, D_003FA310, buf, 0);
    } else if (IS(D_003EE130)) {
        s32 id;
        s32 active;
        s32 i;

        lib_sprintf(name, D_003FA258, D_003FABF0);
        flash_set_variable(self, D_003EE140, name, 0);
        lib_sprintf(name, D_003FA258, D_003FABCC);
        flash_set_variable(self, D_003EE150, name, 0);
        if (D_003FABF4 == 2)
            D_003F8058 = 0;
        else
            D_003F8058 = 1;
        lib_sprintf(name, D_003FA258, 23);
        flash_set_variable(self, D_003EE160, name, 0);
        active = 1;
        lib_sprintf(num, D_003FA258, FUN_00335778(D_00575A21));
        flash_set_variable(self, D_003EE170, num, 0);
        for (i = 0; i < 2; i++) {
            s32 hero = player_pad_index(i);
            Slot *slot = &D_006C2D60[hero];
            s32 n = hero + 1;
            s32 powers;
            s32 j;

            id = slot->id;
            if (slot->actor != 0 && !(actor_get_flags(slot->actor) & 0x800000) && FUN_001ccca8(hero) == 0)
                active = n;
            lib_sprintf(name, D_003FA318, n);
            lib_sprintf(buf, D_003FA258, id);
            flash_set_variable(self, name, buf, 0);
            lib_strcat(name, D_003FA320);
            lib_sprintf(buf, D_003FA328, id + 0x50);
            flash_set_variable(self, name, buf, 0);
            lib_sprintf(name, D_003EE180, n);
            lib_sprintf(buf, D_003FA258, FUN_001aa800(id));
            flash_set_variable(self, name, buf, 0);
            powers = FUN_001cd0c0(slot) + 4;
            lib_sprintf(buf, D_003EE190, n);
            lib_sprintf(name, D_003FA258, powers);
            flash_set_variable(self, buf, name, 1);
            for (j = 0; j < powers; j++) {
                s32 k;
                s32 level = FUN_001aa6a8(id, j);

                FUN_001aa650(u.power, id, j, powers);
                lib_sprintf(name, D_003EE1A0, n, j + 1);
                flash_set_variable(self, name, u.power, 0);
                lib_sprintf(D_006D5650, D_003EE1B0, n, j + 1);
                lib_sprintf(num, D_003FA258, level);
                flash_set_variable(self, D_006D5650, num, 0);
                for (k = 0; k < 5; k++) {
                    s32 boost = FUN_001acaf0(id, j, k);

                    lib_sprintf(D_006D5650, D_003EE1C0, n, j + 1, k + 1);
                    lib_sprintf(num, D_003FA258, boost);
                    flash_set_variable(self, D_006D5650, num, 0);
                }
            }
        }
        lib_sprintf(name, D_003FA258, active);
        flash_set_variable(self, D_003EE1D8, name, 0);
    } else if (IS(D_003EE1E8)) {
        s32 used = 0;
        s32 total = 0;
        s32 n = FUN_001719b8(u.inv.boosts);
        s32 i;

        for (i = 0; i < n; i++) {
            char *item = FUN_00171a88(u.inv.boosts[i].id);
            s32 count = (u16)u.inv.boosts[i].count;

            if (item[0] == 'b') {
                char *kind = item + 6;
                s32 type = 1;
                s32 len = lib_strlen(kind) - 1;
                s32 level;
                s32 j;

                if (lib_strncmp(kind, D_003FA330, len) == 0)
                    type = 5;
                else if (lib_strncmp(kind, D_003FA338, len) == 0)
                    type = 7;
                else if (lib_strncmp(kind, D_003EE1F8, len) == 0)
                    type = 4;
                else if (lib_strncmp(kind, D_003EE208, len) == 0)
                    type = 3;
                else if (lib_strncmp(kind, D_003FA340, len) == 0)
                    type = 6;
                else if (lib_strncmp(kind, D_003FA348, len) == 0)
                    type = 2;
                level = lib_atoi(kind + len);
                type--;
                lib_sprintf(num, D_003FA258, type * 10 + level);
                if (count != 0) {
                    j = count;
                    do {
                        lib_sprintf(D_006D5650, D_003EE218, ++used);
                        flash_set_variable(self, D_006D5650, num, 0);
                        j--;
                    } while (j != 0);
                }
            } else {
                total += count;
            }
        }
        for (i = used + 1; i < 32; i++) {
            lib_sprintf(D_006D5650, D_003EE218, i);
            flash_set_variable(self, D_006D5650, D_003FA350, 0);
        }
        lib_sprintf(D_006D5650, D_003FA258, total);
        flash_set_variable(self, D_003EE228, D_006D5650, 0);
    } else if (IS(D_003EE238)) {
        s32 n = bank_count(u.k[0], D_003EE120);
        s32 k = 0;
        s32 i;

        for (i = n - 4; i < n; i++) {
            char *level = bank_name(u.k[0], D_003EE120, i);

            lib_sprintf(buf, D_003EE250, k++);
            lib_sprintf(num, D_003FA258, i);
            flash_set_variable(self, buf, num, 0);
            __builtin_memcpy(name, D_003EE260, 15);
            lib_strcat(name, level);
            lib_strcat(buf, D_003FA358);
            flash_set_variable(self, buf, name, 0);
        }
    } else if (IS(D_003EE270)) {
        s32 i;

        for (i = 0; i < 15; i++) {
            lib_sprintf(buf, D_003EE280, i);
            if (hero_unlocked(i) || FUN_001105c0(i))
                flash_set_variable(self, buf, D_003FA360, 0);
            else
                flash_set_variable(self, buf, D_003FA350, 0);
            lib_sprintf(buf, D_003EE290, i);
            if (i < 7 && !(i == 3 && FUN_001105a0() == 11))
                lib_sprintf(num, D_003FA258, FUN_001c01b0(i));
            else
                __builtin_memcpy(num, D_003FA360, 2);
            flash_set_variable(self, buf, num, 0);
        }
    } else if (IS(D_003FA368)) {
        flash_set_variable(self, D_003FA370, FUN_00111718(D_004C0120) ? D_003FA360 : D_003FA350, 0);
        flash_set_variable(self, D_003FA378, FUN_00111728(D_004C0120) ? D_003FA360 : D_003FA350, 0);
        flash_set_variable(self, D_003FA380, FUN_001116f0(D_004C0120) ? D_003FA360 : D_003FA350, 0);
        flash_set_variable(self, D_003FA388, FUN_0010a648(D_003FABF8) == 7 ? D_003FA360 : D_003FA350, 0);
        flash_set_variable(self, D_003FA390, FUN_00111750(D_004C0120) ? D_003FA360 : D_003FA350, 0);
        lib_sprintf(num, D_003FA258, D_003A5CE0[D_006C2D60[D_003FA174].id].level);
        flash_set_variable(self, D_003FA398, num, 0);
    } else if (IS(D_003EE2A0)) {
        lib_sprintf(buf, D_003FA258, FUN_0018a808());
        flash_set_variable(self, D_003EE2B0, buf, 0);
    } else if (IS(D_003EE2C0)) {
        if (v < 7) {
            if (v == 3 && FUN_001105a0() == 11)
                __builtin_memcpy(buf, D_003FA3A0, 2);
            else
                lib_sprintf(buf, D_003FA258, FUN_001c0210(v) + 1);
        } else {
            __builtin_memcpy(buf, D_003FA360, 2);
        }
        flash_set_variable(self, D_003EE2D0, buf, 0);
    } else if (IS(D_003EE2E0)) {
        lib_sprintf(buf, D_003FA258, D_003FA224);
        flash_set_variable(self, D_003FA3A8, buf, 0);
    } else if (IS(D_003EE2F0)) {
        s32 n = FUN_001198b0();
        s32 i;

        for (i = 0; i < 8; i++) {
            void *clip;

            if (v + i >= n)
                return;
            lib_sprintf(num, D_003FA3B0, i);
            clip = FUN_00331ad0(self, num, 0);
            if (clip != 0)
                FUN_00331ef0(clip, D_003FA3B8, loc(D_003A5390[v + i], D_003EE300));
        }
    } else if (IS(D_003EE310)) {
        lib_sprintf(buf, D_003FA258, D_003FBF4A);
        flash_set_variable(self, D_003EE320, buf, 0);
    } else if (IS(D_003EE330)) {
        s32 n = bank_count(u.k[0], D_003EE120);
        s32 cur = 0;
        s32 i;

        lib_sprintf(num, D_003FA258, n);
        flash_set_variable(self, D_003FA3C0, num, 0);
        for (i = 0; i < n; i++) {
            char *level = bank_name(u.k[0], D_003EE120, i);

            if (lib_strcasecmp(D_00575A21, level) == 0) {
                cur = i;
                break;
            }
        }
        lib_sprintf(num, D_003FA258, cur);
        flash_set_variable(self, D_003EE340, num, 0);
    } else if (IS(D_003EE350)) {
        s32 n = bank_count(u.k[0], D_003EE120);
        s32 i;

        for (i = 0; i < 11; i++) {
            if (v + i < n) {
                char *level = bank_name(u.k[0], D_003EE120, v + i);
                void *clip;

                lib_sprintf(num, D_003FA3C8, i);
                clip = FUN_00331ad0(self, num, 0);
                if (clip != 0) {
                    lib_strcpy(name, level);
                    lib_strcat(name, D_003FA3D0);
                    lib_strcat(name, bank_text(&u.k[0], &u.k[1], &u.k[2], D_003EE120, level, D_003EE360));
                    FUN_00331e50(clip, D_003FA358, name);
                }
            }
        }
    } else if (IS(D_003EE370)) {
        char *objective = FUN_00110580();

        if (objective[0] != 0) {
            __builtin_memcpy(name, D_003EE388, 20);
            lib_strcat(name, objective);
            flash_set_variable(self, D_003FA3D8, name, 1);
        } else {
            flash_set_variable(self, D_003FA3D8, D_003EE3A0, 1);
        }
    } else if (IS(D_003FA3E0)) {
        lib_sprintf(name, D_003FA258, D_003FA818);
        flash_set_variable(self, D_003FA3E8, name, 0);
    } else if (IS(D_003EE3C0)) {
        lib_sprintf(buf, D_003FA258, FUN_00110560() >> 1);
        flash_set_variable(self, D_003EE3D0, buf, 0);
        flash_set_variable(self, D_003EE3E0, buf, 0);
    } else if (IS(D_003FA3F0)) {
        lib_sprintf(name, D_003FA258, PERCENT(D_003F72C8));
        flash_set_variable(self, D_003EE3F0, name, 0);
        lib_sprintf(name, D_003FA258, PERCENT(D_003F7F80));
        flash_set_variable(self, D_003EE400, name, 0);
        lib_sprintf(name, D_003FA258, PERCENT(FUN_00166340()));
        flash_set_variable(self, D_003EE410, name, 0);
        lib_sprintf(name, D_003FA258, PERCENT(D_003F860C));
        flash_set_variable(self, D_003EE420, name, 0);
        lib_sprintf(name, D_003FA258, D_003FA9A4);
        flash_set_variable(self, D_003EE430, name, 0);
        lib_sprintf(name, D_003FA258, D_003F7DF8);
        flash_set_variable(self, D_003EE440, name, 0);
    } else if (IS(D_003FA3F8)) {
        if (self->parent != 0)
            debug_print(0x40000, D_003EE450, self->parent->name);
    } else if (IS(D_003EE468)) {
        flash_set_variable(self, D_003EE478, D_003FA400, 0);
        flash_set_variable(self, D_003FA408, D_003FA1A8 ? D_003FA360 : D_003FA350, 0);
    } else if (IS(D_003FA410)) {
        lib_sprintf(name, D_003FA258, D_003FABF0);
        flash_set_variable(self, D_003EE140, name, 0);
        if (FUN_0019a390())
            flash_set_variable(self, D_003FA418, D_003FA360, 0);
    } else if (IS(D_003EE488)) {
        s32 i;

        for (i = 0; i < 2; i++) {
            s32 hero = player_pad_index(i);

            lib_sprintf(name, D_003EE498, i);
            lib_sprintf(buf, D_003FA258, hero);
            flash_set_variable(self, name, buf, 0);
        }
    } else if (IS(D_003EE4A8)) {
        Save *save = &D_006D05A0[v];
        if (save->name[0] == 0 || lib_strcasecmp(save->name, D_003FA420) == 0) {
            FUN_00331e50(self, D_003FA428, D_003FA430);
            FUN_00331e50(self, D_003FA358, D_003FA430);
            FUN_00331e50(self, D_003FA438, D_003EE4B8);
            FUN_00331e50(self, D_003FA440, D_003FA430);
        } else if (lib_strcasecmp(save->name, D_003FA448) == 0
                   || !is_one(bank_has(u.k[0], u.k[1], u.k[2], D_003EE300, save->name, D_003FA1E8))) {
            FUN_00331e50(self, D_003FA428, D_003FA450);
            FUN_00331e50(self, D_003FA358, D_003FA430);
            FUN_00331e50(self, D_003FA438, D_003EE4B8);
            FUN_00331e50(self, D_003FA440, D_003FA430);
            asm(""); /* sem código: impede o compilador de juntar este final com o do ramo anterior */
        } else {
            s32 number;
            s32 i;

            FUN_00331ef0(self, D_003FA428, loc(save->name, D_003EE300));
            number = lib_atoi(save->name + 1);
            lib_sprintf(u.saved.chapter, D_003FA458, number);
            FUN_001485d0(u.saved.title, loc(D_003FA460, D_003EE300));
            FUN_00148708(u.saved.title, u.saved.chapter);
            FUN_00331ef0(self, D_003FA358, u.saved.title);
            lib_sprintf(buf, D_003FA258, D_003FA224);
            flash_set_variable(self, D_003FA3A8, buf, 0);
            for (i = 0; i < 2; i++) {
                s32 hero = D_006D05A0[v].hero[i];

                if ((u32)hero >= 15) {
                    FUN_00331e50(self, D_003FA438, D_003EE4B8);
                    FUN_00331e50(self, D_003FA440, D_003FA430);
                    return;
                }
                lib_sprintf(name, D_003FA468, i);
                lib_sprintf(buf, D_003FA258, hero + 1);
                flash_set_variable(self, name, buf, 0);
                lib_sprintf(u.saved.key, D_003FA470, hero + 0x50);
                FUN_001485d0(row32(u.saved.heroes, i), loc(u.saved.key, D_003EE300));
            }
            FUN_001485d0(u.saved.line1, u.saved.heroes[0]);
            FUN_00148708(u.saved.line1, D_003FA478);
            FUN_001486b0(u.saved.line1, u.saved.heroes[1]);
            FUN_00331ef0(self, D_003FA438, u.saved.line1);
            {
                u.saved.levels = D_003EE4C8;

                FUN_001485d0(u.saved.line2, loc(D_003FA4B0, D_003EE300));
                FUN_00148708(u.saved.line2, D_003FA2A8);
                FUN_001486b0(u.saved.line2, loc(u.saved.levels.s[(D_006D05A0 + v)->difficulty], D_003EE300));
                FUN_00331ef0(self, D_003FA440, u.saved.line2);
            }
            D_003FA224 = v;
        }
    } else if (IS(D_003EE4E0)) {
        if (v == 6 || v == -1)
            goto blank;
        {
            Save *save = &D_006D05A0[v];
            s32 i;

            u.details.levels = D_003EE4C8;
            debug_print(0x40000, D_003EE4F8, save->name);
            if (save->name[0] == 0 || lib_strcasecmp(save->name, D_003FA420) == 0
                || lib_strcasecmp(save->name, D_003FA448) == 0
                || !is_one(bank_has(u.details.k[0], u.details.k[1], u.details.k[2], D_003EE300, save->name, D_003FA1E8))) {
            blank:
                FUN_00148600(u.empty, D_003FA2A8);
                FUN_00331ef0(self, D_003FA438, u.empty);
                FUN_00331ef0(self, D_003FA440, u.empty);
            } else {
                for (i = 0; i < 2; i++) {
                    lib_sprintf(u.details.key, D_003FA470, D_006D05A0[v].hero[i] + 0x50);
                    FUN_001485d0(row64(u.details.heroes, i), loc(u.details.key, D_003EE300));
                }
                FUN_001485d0(u.details.line2, loc(u.details.levels.s[(D_006D05A0 + v)->difficulty], D_003EE300));
                FUN_001485d0(u.details.line1, u.details.heroes[0]);
                FUN_00148708(u.details.line1, D_003FA478);
                FUN_001486b0(u.details.line1, u.details.heroes[1]);
                FUN_00331ef0(self, D_003FA438, u.details.line1);
                FUN_00331ef0(self, D_003FA440, u.details.line2);
            }
        }
    } else if (IS(D_003EE508)) {
        s32 won = 0;
        s32 i;

        lib_sprintf(buf, D_003FA258, D_003FA224);
        flash_set_variable(self, D_003FA3A8, buf, 0);
        for (i = 0; i < 6; i++) {
            Save *save;

            lib_sprintf(buf, D_003FA4B8, i);
            save = &D_006D05A0[i];
            if (save->f10 != 0 || save->name[0] == 0 || lib_strcasecmp(save->name, D_003FA420) == 0) {
                flash_set_variable(self, buf, D_003FA4C0, 0);
            } else if (lib_strcasecmp(save->name, D_003FA448) == 0) {
                flash_set_variable(self, buf, D_003FA450, 0);
            } else if (save->won != 0) {
                flash_set_variable(self, buf, D_003FA4C8, 0);
                won = 1;
            } else {
                if (bank_has(u.k[0], u.k[1], u.k[2], D_003EE300, save->name, D_003FA1E8)) {
                    __builtin_memcpy(D_006D5650, D_003EE260, 15);
                    lib_strcat(D_006D5650, save->name);
                } else {
                    __builtin_memcpy(D_006D5650, D_003FA450, 7);
                }
                flash_set_variable(self, buf, D_006D5650, 0);
            }
        }
        if (won || FUN_0019be28()) {
            flash_set_variable(self, D_003FA4D0, D_003FA360, 0);
            FUN_00119820();
        }
    } else if (IS(D_003FA4D8)) {
        Slot *slot = &D_006C2CA8[v];

        lib_sprintf(name, D_003FA258, D_003A5CE0[slot->id].level);
        flash_set_variable(self, D_003EE518, name, 1);
        lib_sprintf(name, D_003FA258, ROUND(D_003A5CE0[slot->id].exp));
        flash_set_variable(self, D_003EE528, name, 1);
        lib_sprintf(name, D_003FA258, ROUND(FUN_001abd20(slot->level)));
        flash_set_variable(self, D_003EE538, name, 1);
        lib_sprintf(name, D_003FA4E0, ROUND(slot->health), ROUND(slot->maxHealth));
        FUN_00331e50(self, D_003EE548, name);
        lib_sprintf(name, D_003FA4E0, ROUND(slot->energy), ROUND(slot->maxEnergy));
        FUN_00331e50(self, D_003EE558, name);
        lib_strcpy(buf, D_003A6868[slot->id]);
        lib_strcat(buf, D_003FA4E8);
        FUN_00331ef0(self, D_003FA4F0, loc(buf, D_003EE568));
    } else if (IS(D_003FA4F8)) {
        lib_sprintf(buf, D_003FA258, FUN_00110340());
        flash_set_variable(self, D_003EE578, buf, 0);
    }
}
