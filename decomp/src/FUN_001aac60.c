/* Valor de um poder do jogador: base(personagem) * (escala do nivel + bonus dos itens) * fator. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; s8 chr; u8 pad[0x1B]; f32 mult; u8 pad2[0x94]; } Player;

extern Obj *D_003F7540;
extern Player D_006C2D60[];
extern const char *D_003A68E8[];
extern const char *D_003A6828[];
extern const char *D_003A9DE8[];
extern const char *D_003A6400[];
extern const char D_003D4AF8[];
extern const char D_003D4B20[];
extern const char D_003D4B30[];
extern u64 D_003D4B40[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void *lib_memset(void *dst, s32 v, s32 n);
extern char *lib_strcat(char *dst, const char *src);
extern f32 FUN_001ac7d0(s32 player, s32 slot, u8 attr, const char *name);

static inline Player *get_player(s32 id)
{
    Player *p = D_006C2D60;
    if (p->id != id)
        p = &D_006C2D60[1];
    return p;
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline f32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *self = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &a, &b, &c);
}

f32 FUN_001aac60(s32 player, s32 slot, s32 level)
{
    Player *p = get_player(player);
    f32 base, scale;
    const char *dmg;

    base = query(D_003D4AF8, D_003A68E8[p->chr], D_003A6828[player]);
    dmg = D_003D4B20;
    scale = query(D_003D4B30, dmg, D_003A9DE8[level]);

    if (level > 0) {
        f32 bonus = 0.0f;
        s32 i;

        for (i = 2; i < 8; i++) {
            u64 buf[4];

            lib_memset(buf, 0, 0x20);
            __builtin_memcpy(buf, D_003D4B40, 9);
            lib_strcat((char *)buf, D_003A6400[i]);
            lib_strcat((char *)buf, dmg);
            bonus += FUN_001ac7d0(player, slot, i, (char *)buf);
        }
        if (bonus > 0.0f)
            scale += bonus;
    }
    return base * scale * p->mult;
}
