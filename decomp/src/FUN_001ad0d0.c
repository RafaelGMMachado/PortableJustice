#include "../include/function_names.h"
#include "../include/common.h"

/* Sobe o nivel do personagem e soma os valores de cada nivel lidos da tabela. Nomes sao hipoteses. */
struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct Prog {
    u8 b0, b1, b2;
    u8 level;
    s32 total;
    s32 unk8;
    f32 delta;
    f32 base;
    u8 pad14[0x64];
} Prog;

extern Obj *D_003F7540;
extern Prog D_003A5CE0[];
extern const char *D_003A68E8[];
extern char D_003D4AC0[];
extern char D_003D4AD8[];
extern char D_003D4AE8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern f32 FUN_001abd20(s32);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline f32 get_float(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline s32 get_int(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

void FUN_001ad0d0(s32 who, s32 level)
{
    Prog *p = &D_003A5CE0[who];

    if (p->level < level) {
        s32 total = 0;
        s32 i;

        p->level = level;
        p->unk8 = 0;
        p->base = get_float(D_003D4AC0, D_003A68E8[level], D_003D4AD8);
        p->delta = FUN_001abd20(level) - p->base;
        for (i = 1; i <= level; i++) {
            total += get_int(D_003D4AC0, D_003A68E8[i], D_003D4AE8);
        }
        p->total = total;
    }
}
