/* Gasta um ponto para subir o nivel de um poder do heroi e refaz vida, energia ou outro valor. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 a, b, c, d; } Key;
typedef struct Slot { u8 level; u8 boost[10]; } Slot;
typedef struct Save { u8 p0[4]; s32 points; u8 p8[0xC]; Slot slot[9]; u8 p77; } Save;
typedef struct HeroObj { u8 p0[0x368]; s32 f368; } HeroObj;
typedef struct Hero {
    s32 id;                 /* 0x00 */
    s8 kind;                /* 0x04 */
    u8 p5[0x10 - 5];
    f32 health;             /* 0x10 */
    u8 p14[0x48 - 0x14];
    f32 power;              /* 0x48 */
    u8 p4C[0x6C - 0x4C];
    HeroObj *obj;           /* 0x6C */
} Hero;

extern Save D_003A5CE0[];
extern char *D_003A6828[];
extern char *D_003A68E8[];
extern char D_003D4AF8[], D_003D4B10[];
extern Any *D_003F7540;

extern s32 FUN_001aa628(s32, s32);
extern void FUN_001aa750(Hero *, s32, u8);
extern s32 FUN_001cd0c0(Hero *);
extern void FUN_001bf6d0(s32);
extern void FUN_001c87a0(s32, s32);
extern f32 FUN_001aaaa8(Hero *, f32);
extern f32 FUN_001aaec8(Hero *, f32);
extern void FUN_001abb80(Hero *);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);

static inline Any *get_db(void) {
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

static inline f32 find(char *name, char *field, char *table) {
    Any *db = get_db();
    VEnt *e = &db->vt[10];
    char *self = (char *)db + e->delta;
    Key a, b, c;

    string_key_make(&a, name);
    string_key_make(&b, field);
    string_key_make(&c, table);
    return ((f32 (*)())e->fn)(self, &a, &b, &c);
}

/* linha i de um campo da tabela de progresso (passo de um Save) */
static inline void *row(void *base, s32 i) { return (char *)base + i * sizeof(Save); }

void hero_upgrade_power(Hero *hero, s32 slot)
{
    s32 n;
    Save *t = D_003A5CE0;
    s32 *points = (s32 *)row(&t->points, hero->id);
    u8 *level;

    if (*points <= 0)
        return;
    level = &((Slot *)row(t->slot, hero->id))[slot].level;
    if (*level < 5) {
        --*points;
        ++*level;
        FUN_001aa750(hero, FUN_001aa628(hero->id, slot), *level);
        if (slot >= FUN_001cd0c0(hero))
            FUN_001bf6d0(hero->obj->f368);
        FUN_001c87a0(hero->obj->f368, 20);
    }
    n = FUN_001cd0c0(hero);
    if (slot == n + 1) {
        hero->health = find(D_003D4AF8, D_003A68E8[hero->kind], D_003A6828[hero->id]);
        hero->health = FUN_001aaaa8(hero, hero->health);
    } else if (slot == n + 2) {
        hero->power = find(D_003D4B10, D_003A68E8[hero->kind], D_003A6828[hero->id]);
        hero->power = FUN_001aaec8(hero, hero->power);
    } else if (slot == n + 3) {
        FUN_001abb80(hero);
    }
}
