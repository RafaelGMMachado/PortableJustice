/* Recarga de um poder: consulta o tempo, soma o bonus do atributo 3 e guarda em quadros. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; } Hero;
typedef struct { u8 pad[0x5A4]; s16 cooldown; u16 pad5a6; Hero *hero; } Self;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003A9DA8[];
extern char D_003D5F50[];
extern char D_003D5F60[];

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

static inline s32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

s32 FUN_001bf4e8(Self *self)
{
    if (self->cooldown == 0) {
        s32 slot = FUN_001cd0c0(self->hero);
        s32 kind = FUN_001aa720(self->hero, slot);
        s32 value = query(D_003A9DA8[self->hero->id], D_003D5F50, D_003A9DE8[kind]);
        f32 bonus;

        bonus = FUN_001ac7d0(self->hero->id, slot, 3, D_003D5F60);
        if (bonus > 0.0f)
            self->cooldown = (value + bonus) * 60.0f;
        else
            self->cooldown = value * 60;
    }
    return self->cooldown;
}
