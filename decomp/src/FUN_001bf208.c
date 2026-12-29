#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; } Hero;
typedef struct { u8 pad[0x598]; f32 chance; u8 pad59c[0xC]; Hero *hero; } Self;
typedef struct { u32 seed; } Rand;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003A9DA8[];
extern char D_003D5F28[];
extern char D_003D5F38[];
extern Rand D_003F7278;

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_001cd0c0(Hero *hero);
extern unsigned char FUN_001aa720(Hero *hero, s32 slot);
extern f32 FUN_001ac7d0(s32 player, s32 slot, u8 attr, const char *name);

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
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
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline f32 frand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

s32 FUN_001bf208(Self *self)
{
    f32 chance = self->chance;

    if (chance < 0.0f) {
        s32 slot = FUN_001cd0c0(self->hero);
        s32 kind = FUN_001aa720(self->hero, slot);
        f32 value = query(D_003A9DA8[self->hero->id], D_003D5F28, D_003A9DE8[kind]);

        chance = value + FUN_001ac7d0(self->hero->id, slot, 5, D_003D5F38);
        self->chance = chance;
    }
    return frand() < chance;
}
