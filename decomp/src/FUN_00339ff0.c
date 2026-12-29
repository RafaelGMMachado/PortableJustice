/* FUN_00339ff0: comandos que o menu em Flash manda para o jogo, segunda parte (nome, argumentos, numero).
 * Irma da FUN_00338800. Nomes de campos e funcoes sao hipoteses; os textos vem do binario. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct Team { s32 a, b; } Team;
typedef struct Name20 { char s[20]; } Name20;
typedef struct Sound { s32 f0; void *data; } Sound;
typedef struct Text { u8 p0[0x61]; s8 dy; u8 p62[0x80 - 0x62]; s64 f80; s64 f88; } Text;
typedef struct HeroObj { u8 p0[0x540]; f32 f540; } HeroObj;
typedef struct Hero {
    s32 id;                 /* 0x00 */
    s8 kind;                /* 0x04 */
    u8 p5[0x10 - 5];
    f32 health;             /* 0x10 */
    u8 p14[0x20 - 0x14];
    f32 healthMul;          /* 0x20 */
    f32 powerMul;           /* 0x24 */
    u8 p28[0x48 - 0x28];
    f32 power;              /* 0x48 */
    u8 p4C[0x6C - 0x4C];
    HeroObj *obj;           /* 0x6C */
    u8 p70[0x80 - 0x70];
    f32 f80;                /* 0x80 */
    u8 p84[0xB8 - 0x84];
} Hero;

extern s32 lib_strcmp(char *, char *);
extern s32 lib_sprintf(char *, char *, ...);
extern char *lib_strcat(char *, char *);
extern s32 lib_atoi(char *);
extern void debug_print(s32, char *, ...);
extern void flash_set_variable(void *, char *, char *, s32);
extern void FUN_00335400(void *, s32 *, s32, char *);
extern void FUN_003354b8(void *, char (*)[32], s32, char *);
extern void FUN_00331ef0(void *, char *, u16 *);
extern Text *FUN_00331da0(void *, char *, s32);
extern void *FUN_00331ad0(void *, char *, s32);
extern void FUN_00332088(void *, char *, s32);
extern s32 FUN_0033e980(Text *);
extern s32 FUN_0033eb20(Text *);
extern s32 FUN_0033e9e8(Text *);
extern void FUN_003303e8(s32);
extern Sound *lump_find_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void menu_audio_play(char *);
extern s32 card_command(s32, s32, s32);
extern void FUN_0014fe28(char *);
extern s32 FUN_0014fd48(void);
extern void FUN_00110400(Team *);
extern char *FUN_00110580(void);
extern s32 FUN_001105a0(void);
extern s32 FUN_00110340(void);
extern s32 FUN_00110348(void);
extern void FUN_00161d90(void);
extern void hero_set_boost(s32, s32, s32, u8 *);
extern s32 FUN_001cd0f0(s32);
extern s32 FUN_001cd0c0(Hero *);
extern void FUN_001bf6d0(s32);
extern s32 FUN_001aa6a8(s32, s32);
extern f32 FUN_001ac9b0(s32, s32, s32);
extern f32 FUN_001aaaa8(Hero *, f32);
extern f32 FUN_001aaec8(Hero *, f32);
extern void FUN_001abb80(Hero *);
extern void hero_upgrade_power(Hero *, s32);
extern s32 FUN_001c0230(s32);
extern void FUN_001c02a8(s32, u8);
extern void FUN_001c0070(s32, u8);
extern void FUN_00118780(void *, s32);
extern void FUN_001ad2b0(s32);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern void string_manager_create(void);
extern void FUN_00148600(u16 *, char *);
extern void FUN_00148708(u16 *, char *);
extern void FUN_001486b0(u16 *, u16 *);
extern void FUN_001485d0(u16 *, u16 *);

extern char D_003EE300[], D_003EE388[], D_003EE7D8[], D_003EED90[], D_003EEDA0[], D_003EEDB8[], D_003EEDD0[];
extern char D_003EEDE0[], D_003EEDF0[], D_003EEE00[], D_003EEE10[], D_003EEE20[], D_003EEE38[], D_003EEE48[];
extern char D_003EEE58[], D_003EEE70[], D_003EEE80[], D_003EEE90[], D_003EEEA0[], D_003EEEB0[], D_003EEEC8[];
extern char D_003EEED8[], D_003EEEF0[], D_003EEF00[], D_003EEF10[], D_003EEF40[], D_003EEF50[], D_003EEF60[];
extern char D_003EEF78[], D_003EEF88[], D_003EEFA0[], D_003EEFB0[], D_003EEFC0[], D_003EEFD0[], D_003EEFE0[];
extern char D_003EEFF0[], D_003EF008[], D_003EF018[], D_003EF028[], D_003EF040[], D_003EF050[], D_003EF060[];
extern char D_003EF070[], D_003EF088[], D_003FA258[], D_003FA2A8[], D_003FA350[], D_003FA360[], D_003FA3D8[];
extern char D_003FA758[], D_003FA768[], D_003FA770[], D_003FA778[], D_003FA780[], D_003FA788[], D_003FA790[];
extern char D_003FA798[], D_003FA7A0[], D_003FA7A8[], D_003FA7B0[], D_003FA7B8[], D_003FA7C0[], D_004C2200[];
extern char D_006D5650[];
extern Hero D_006C2D60[];
extern char *D_003A5390[];
extern u8 D_003A63E8[];
extern char *D_003A6828[];
extern char *D_003A68E8[];
extern u8 D_003F5A81[];
extern void *D_003F6EFC;
extern Any *D_003F7540;
extern Any *D_003F81D0;
extern Team D_003FA760[];
extern s32 D_003F7604;
extern s32 D_003F8058;
extern s32 D_003F8064;
extern s32 D_003FA0FC;
extern s32 D_003FA174;
extern s32 D_003FA1B4;
extern s32 D_003FA210;
extern s32 D_003FA22C;
extern s32 D_003FA240;
extern s32 D_003FA244;
extern s32 D_003FABF0;

/* variaveis deste arquivo no original: acesso por gp */
#ifdef __mips__
__asm__(".extern D_003F7604, 4");
__asm__(".extern D_003F8058, 4");
__asm__(".extern D_003FA0FC, 4");
__asm__(".extern D_003FA174, 4");
__asm__(".extern D_003FA1B4, 4");
__asm__(".extern D_003FA210, 4");
__asm__(".extern D_003FA22C, 4");
__asm__(".extern D_003FA240, 4");
__asm__(".extern D_003FA244, 4");
#endif

#define IS(s) (!FUN_00374f74(cmd, s))
#define SET(name, value) FUN_00333fb0(movie, name, value, 0)
#define LOG 0x40000

/* textos e numeros lidos dos argumentos; do 0x40 em diante, divididos entre os comandos */
struct Locals {
    char a[16];             /* 0x00 */
    char b[16];             /* 0x10 */
    s32 v[8];               /* 0x20 */
    union {
        Team team;
        struct { u8 boost[16]; Key k0, k1, k2; } s;
        struct { char arg[2][32]; char arg2[2][32]; char arg4[4][32]; u16 w[64]; } t;
        struct { char n0[16]; char n1[16]; u16 w[64]; } m;
    } u;
};

/* isdigit: tabela de tipos de caractere */
static inline s32 is_digit(s32 c) { return *(c + D_003F5A81) & 4; }

static inline Any *get_db(void) {
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

static inline f32 find(Key *a, Key *b, Key *c, char *name, char *field, char *table) {
    Any *db = get_db();
    VEnt *e = &db->vt[10];
    char *self = (char *)db + e->delta;

    string_key_make(a, name);
    string_key_make(b, field);
    string_key_make(c, table);
    return ((f32 (*)())e->fn)(self, a, b, c);
}

static inline Any *get_strings(void) {
    if (D_003F81D0 == 0) string_manager_create();
    return D_003F81D0;
}

/* texto traduzido `name` da tabela `table` */
static inline u16 *text(Any *o, char *name, char *table) {
    VEnt *e = &o->vt[3];

    return e->fn((char *)o + e->delta, name, table);
}

void flash_command_menu2(void *movie, char *cmd, char *args, s32 n)
{
    struct Locals l;

    if (IS(D_003FA758)) {
        D_003F8064 = n ^ 1;
        D_003F8058 = 1;
    } else if (IS(D_003EED90)) {
        Sound *s = lump_find_entry(D_003F6EFC, args, 1);

        if (s)
            FUN_001a43f8(s->data, 0, 1.0f);
        else
            debug_print(LOG, D_003EEDA0, args);
    } else if (IS(D_003EEDB8)) {
        menu_audio_play(args);
    } else if (IS(D_003EEDD0)) {
        if (is_digit(args[0]))
            FUN_0014fe28(D_003A5390[n]);
        else
            FUN_0014fe28(args);
    } else if (IS(D_003EEDE0)) {
        char *s;

        l.u.team = D_003FA760[0];
        FUN_00110400(&l.u.team);
        s = FUN_00110580();
        if (*s) {
            *(Name20 *)D_006D5650 = *(Name20 *)D_003EE388;
            lib_strcat(D_006D5650, s);
            flash_set_variable(movie, D_003FA3D8, D_006D5650, 1);
        }
        lib_sprintf(D_006D5650, D_003FA258, l.u.team.a);
        SET(D_003EE7D8, D_006D5650);
        lib_sprintf(D_006D5650, D_003FA258, l.u.team.b);
        SET(D_003EEDF0, D_006D5650);
    } else if (IS(D_003FA768)) {
        debug_print(LOG, D_003FA770, args);
    } else if (IS(D_003EEE00)) {
        D_003F8058 = 0;
    } else if (IS(D_003EEE10)) {
        FUN_00161d90();
    } else if (IS(D_003EEE20)) {
        D_003FA174 = -1;
    } else if (IS(D_003EEE38)) {
        D_003FA210 = 1;
        FUN_003303e8(-1);
    } else if (IS(D_003EEE48)) {
        s32 player, slot, base;
        Hero *hero;

        FUN_00335400(movie, l.v, 5, args);
        player = l.v[0] - 1;
        slot = l.v[2] - 1;
        l.u.s.boost[0] = l.v[4] / 10 + 1;
        l.u.s.boost[1] = l.v[4] % 10;
        hero_set_boost(l.v[1], slot, l.v[3] - 1, l.u.s.boost);
        hero = &D_006C2D60[player];
        base = FUN_001cd0f0(player);
        if (slot >= FUN_001cd0c0(hero))
            FUN_001bf6d0(player);
        if (slot == base) {
            if (l.u.s.boost[0] == 7) {
                f32 f = FUN_001ac9b0(hero->id, slot, FUN_001aa6a8(hero->id, slot));

                hero->f80 = f;
                hero->obj->f540 = f;
            }
        } else if (slot == base + 1) {
            hero->health = find(&l.u.s.k0, &l.u.s.k1, &l.u.s.k2, D_003EEE58, D_003A68E8[hero->kind], D_003A6828[hero->id]);
            hero->health = FUN_001aaaa8(hero, hero->health) * hero->healthMul;
        } else if (slot == base + 2) {
            hero->power = find(&l.u.s.k0, &l.u.s.k1, &l.u.s.k2, D_003EEE70, D_003A68E8[hero->kind], D_003A6828[hero->id]);
            hero->power = FUN_001aaec8(hero, hero->power) * hero->powerMul;
        } else if (slot == base + 3) {
            FUN_001abb80(hero);
        }
    } else if (IS(D_003EEE80)) {
        debug_print(LOG, D_003EEE90);
        lib_sprintf(l.a, D_003FA258, D_003FA244);
        SET(D_003EEEA0, l.a);
    } else if (IS(D_003EEEB0)) {
        s32 i;

        for (i = 0; i < 23; i++) {
            lib_sprintf(l.a, D_003EEEC8, i + 1);
            lib_sprintf(l.b, D_003FA258, D_003A63E8[i]);
            SET(l.a, l.b);
        }
    } else if (IS(D_003EEED8)) {
        s32 i;

        for (i = 0; i < 7; i++) {
            lib_sprintf(l.a, D_003EEEF0, i);
            lib_sprintf(l.b, D_003FA258, FUN_001c0230(i));
            SET(l.a, l.b);
        }
    } else if (IS(D_003EEF00)) {
        s32 hero;
        u8 costume;

        FUN_00335400(movie, l.v, 2, args);
        hero = l.v[0];
        costume = l.v[1];
        if (hero == 3 && FUN_001105a0() == 11)
            debug_print(LOG, D_003EEF10);
        else
            FUN_001c02a8(hero, costume);
    } else if (IS(D_003EEF40)) {
        FUN_00335400(movie, l.v, 2, args);
        FUN_001c0070(l.v[0], l.v[1]);
    } else if (IS(D_003EEF50)) {
        FUN_003354b8(movie, l.u.t.arg2, 2, args);
        FUN_00331ef0(movie, l.u.t.arg2[0], text(get_strings(), l.u.t.arg2[1], D_003EEF60));
    } else if (IS(D_003EEF78)) {
        if (n) {
            FUN_00118780(D_004C2200, 0);
            D_003FA1B4 = 1;
        } else {
            D_003FA1B4 = 0;
        }
    } else if (IS(D_003EEF88)) {
        if (FUN_0014fd48()) {
            SET(D_003EEFA0, D_003FA360);
            D_003FA1B4 = 1;
        } else {
            SET(D_003EEFA0, D_003FA350);
            D_003FA1B4 = 0;
        }
    } else if (IS(D_003EEFB0)) {
        D_003FA22C = n;
    } else if (IS(D_003EEFC0)) {
        FUN_00335400(movie, l.v, 2, args);
        D_003FABF0 = l.v[0] + 1;
        D_003F7604 = l.v[1] + 1;
        FUN_001ad2b0(0);
        FUN_003303e8(-1);
    } else if (IS(D_003FA778)) {
        D_003F8064 = D_003FA0FC = n - 1;
    } else if (IS(D_003FA780)) {
        Text *o;

        FUN_003354b8(movie, l.u.t.arg, 2, args);
        o = FUN_00331da0(movie, l.u.t.arg[0], 0);
        if (o)
            o->dy = lib_atoi(l.u.t.arg[1]);
    } else if (IS(D_003EEFD0)) {
        Text *o = FUN_00331da0(movie, args, 0);

        if (o) {
            void *c;

            if (FUN_0033e980(o)) {
                c = FUN_00331ad0(movie, D_003FA788, 0);
                if (c) FUN_00332088(c, D_003FA790, 1);
            } else {
                c = FUN_00331ad0(movie, D_003EEFE0, 0);
                if (c) FUN_00332088(c, D_003FA798, 1);
                c = FUN_00331ad0(movie, D_003FA788, 0);
                if (c) FUN_00332088(c, D_003FA798, 1);
            }
        }
    } else if (IS(D_003EEFF0)) {
        Text *o = FUN_00331da0(movie, args, 0);

        if (o && FUN_0033e980(o)) {
            void *c = FUN_00331ad0(movie, D_003FA788, 0);

            if (c) FUN_00332088(c, D_003FA790, 1);
            if (!FUN_0033eb20(o)) {
                c = FUN_00331ad0(movie, D_003EEFE0, 0);
                if (c) FUN_00332088(c, D_003FA798, 1);
            }
        }
    } else if (IS(D_003EF008)) {
        Text *o = FUN_00331da0(movie, args, 0);

        if (o && FUN_0033e980(o)) {
            void *c = FUN_00331ad0(movie, D_003EEFE0, 0);

            if (c) FUN_00332088(c, D_003FA790, 1);
            if (!FUN_0033e9e8(o)) {
                c = FUN_00331ad0(movie, D_003FA788, 0);
                if (c) FUN_00332088(c, D_003FA798, 1);
            }
        }
    } else if (IS(D_003EF018)) {
        D_003FA240 = card_command(9, 0, 0);
        debug_print(LOG, D_003EF028, D_003FA240);
    } else if (IS(D_003EF040)) {
        FUN_003354b8(movie, l.u.t.arg, 2, args);
        FUN_00331ef0(movie, l.u.t.arg[0], text(get_strings(), l.u.t.arg[1], D_003EE300));
    } else if (IS(D_003EF050)) {
        FUN_003354b8(movie, l.u.t.arg4, 4, args);
        if (l.u.t.arg4[0][0] == '1') {
            FUN_00148600(l.u.t.w, l.u.t.arg4[2]);
            FUN_00148708(l.u.t.w, D_003FA2A8);
            FUN_001486b0(l.u.t.w, text(get_strings(), l.u.t.arg4[3], D_003EE300));
        } else {
            FUN_001485d0(l.u.t.w, text(get_strings(), l.u.t.arg4[3], D_003EE300));
            FUN_00148708(l.u.t.w, D_003FA2A8);
            FUN_00148708(l.u.t.w, l.u.t.arg4[2]);
        }
        FUN_00331ef0(movie, l.u.t.arg4[1], l.u.t.w);
    } else if (IS(D_003EF060)) {
        lib_sprintf(l.u.m.n0, D_003FA258, FUN_00110348() + 1);
        lib_sprintf(l.u.m.n1, D_003FA258, FUN_00110340());
        FUN_001485d0(l.u.m.w, text(get_strings(), D_003FA7A0, D_003EE300));
        FUN_00148708(l.u.m.w, D_003FA2A8);
        FUN_00148708(l.u.m.w, l.u.m.n0);
        FUN_00148708(l.u.m.w, D_003FA2A8);
        FUN_001486b0(l.u.m.w, text(get_strings(), D_003FA7A8, D_003EE300));
        FUN_00148708(l.u.m.w, D_003FA2A8);
        FUN_00148708(l.u.m.w, l.u.m.n1);
        FUN_00148708(l.u.m.w, D_003FA7B0);
        FUN_00331ef0(movie, D_003FA7B8, l.u.m.w);
    } else if (IS(D_003EF070)) {
        Text *o = FUN_00331da0(movie, args, 0);

        if (o)
            o->f88 = o->f80;
    } else if (IS(D_003FA7C0)) {
        FUN_003303e8(-1);
    } else if (IS(D_003EF088)) {
        s32 player;

        FUN_00335400(movie, l.v, 2, args);
        player = l.v[0] - 1;
        hero_upgrade_power(&D_006C2D60[player], l.v[1] - 1);
    }
}
