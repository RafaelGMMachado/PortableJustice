#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

typedef struct {
    u8 locked;
    u8 skins;
    u8 newest;
    u8 level;
    s32 points;
    f32 xp;
    f32 xp_next;
    f32 xp_total;
    char pad14[0x64];
} Hero;

extern Hero D_003A5CE0[];
extern const char *D_003A68E8[];
extern char D_003D4AC0[], D_003D4AD8[], D_003D4AE8[];
extern f32 FUN_001abd20(s32 level);

static inline f32 query_f(const char *table, const char *row, const char *col)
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

static inline s32 query_i(const char *table, const char *row, const char *col)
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

void FUN_001aa3b0(s32 id, s32 level)
{
    Hero *h = &D_003A5CE0[id];

    if (h->locked) {
        s32 i;
        s32 points;

        h->locked = 0;
        h->level = level;
        h->xp = 0.0f;
        h->xp_total = query_f(D_003D4AC0, D_003A68E8[level], D_003D4AD8);
        h->xp_next = FUN_001abd20(level) - h->xp_total;
        if (h->xp_next < 0.0f)
            h->xp_next = 0.0f;
        points = 0;
        for (i = 1; i <= level; i++)
            points += query_i(D_003D4AC0, D_003A68E8[i], D_003D4AE8);
        h->points = points;
    }
}
