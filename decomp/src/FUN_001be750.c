/* FUN_001be750: valor inteiro por golpe, calculado uma vez, guardado em cache e acrescido do bonus. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; u8 pad[0x24]; f32 melee; f32 ranged; } Player;
typedef struct { Player *player; } Info;
typedef struct { u8 pad[0x572]; s16 cache[27]; Info info; } Actor;
typedef struct { u8 b0[3]; s8 chr; u8 pad[0x74]; } Row;
typedef struct { const char *name[4]; } Tables;

extern Obj *D_003F7540;
extern Row D_003A5CE0[];
extern const char *D_003A68E8[];
extern const char *D_003A6828[];
extern const char *D_003A9DE8[];
extern const Tables D_003D5E20;
extern const char D_003D5E30[];
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_001cd0c0(Player *p);
extern unsigned char FUN_001aa720(Player *p, s32 v);
extern f32 FUN_001bf428(Actor *self);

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

static inline s32 queryi(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[11];
    char *self = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(self, &a, &b, &c);
}

s16 FUN_001be750(Actor *self, s32 which, s32 idx)
{
    s16 v = self->cache[idx];
    f32 r;

    if (v == 0) {
        Tables tables = D_003D5E20;
        s32 level = FUN_001aa720(self->info.player, FUN_001cd0c0(self->info.player));
        f32 scale;

        v = queryi(tables.name[which],
                   charname(self->info.player->id),
                   D_003A6828[self->info.player->id]);
        scale = query(D_003D5E30, D_003A9DE8[level], D_003A6828[self->info.player->id]);
        scale += which < 2 ? self->info.player->melee : self->info.player->ranged;
        v = v * scale + 0.5f;
        self->cache[idx] = v;
    }
    r = FUN_001bf428(self);
    if (r > 0.0f)
        v += (s32)(r * v + 0.5f);
    return v;
}
