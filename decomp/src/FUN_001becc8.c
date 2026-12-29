/* Valor por slot com cache: consulta o banco de dados quando o cache e negativo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { s32 id; } Hero;
typedef struct { u8 pad[0x584]; f32 cache[8]; u8 pad2[4]; Hero *hero; } Self;
typedef struct { const char *name[4]; } Names;

extern Obj *D_003F7540;
extern const char *D_003A9DE8[];
extern const char *D_003A9DA8[];
extern Names D_003D5EC0;

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_001cd0c0(Hero *hero);
extern unsigned char FUN_001aa720(Hero *hero, s32 slot);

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

static inline f32 *at(f32 *a, s32 i)
{
    return &a[i];
}

f32 FUN_001becc8(Self *self, s32 slot)
{
    f32 *cache = at(self->cache, slot);
    f32 value = *cache;

    if (value < 0.0f) {
        s32 kind = FUN_001aa720(self->hero, FUN_001cd0c0(self->hero));
        Names names = D_003D5EC0;
        value = query(D_003A9DA8[self->hero->id], names.name[slot], D_003A9DE8[kind]);
        *cache = value;
    }
    return value;
}
