/* Dano de um golpe: base(personagem) * (escala do nivel + atributo) com bonus dos itens. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; u8 pad[0x24]; f32 melee; f32 ranged; } Player;
typedef struct { Player *player; } Info;
typedef struct { u8 pad[0x5A8]; Info info; } Actor;
typedef struct { u8 b0[3]; s8 chr; u8 pad[0x74]; } Row;
typedef struct { const char *name[4]; } Tables;

extern Obj *D_003F7540;
extern Row D_003A5CE0[];
extern const char *D_003A68E8[];
extern const char *D_003A6828[];
extern const char *D_003A9DE8[];
extern const Tables D_003D5E20;
extern const char D_003D5E30[];
extern const char D_003D5E48[];
extern const char D_003D5E60[];
extern const char D_003D5E78[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern f32 FUN_001ac7d0(s32 player, s32 slot, u8 attr, const char *name);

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

static inline const char *charname(s32 id)
{
    Row *r = &D_003A5CE0[id];
    return D_003A68E8[r->chr];
}

f32 FUN_001bea20(Actor *self, s32 which, s32 unused, s32 slot, s32 level)
{
    Tables tables = D_003D5E20;
    f32 base, scale, bonus;

    base = query(tables.name[which],
                 charname(self->info.player->id),
                 D_003A6828[self->info.player->id]);
    scale = query(D_003D5E30, D_003A9DE8[level], D_003A6828[self->info.player->id]);
    scale += which < 2 ? self->info.player->melee : self->info.player->ranged;
    base *= scale;

    bonus = FUN_001ac7d0(self->info.player->id, slot, 2, D_003D5E48);
    bonus += FUN_001ac7d0(self->info.player->id, slot, 4, D_003D5E60);
    bonus += FUN_001ac7d0(self->info.player->id, slot, 6, D_003D5E78);
    if (bonus > 0.0f)
        base += bonus * base;
    return base;
}
