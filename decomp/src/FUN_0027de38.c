/* FUN_0027de38: monta uma cor/vetor (x, y, z, 0) a partir da linha idx de uma tabela do banco de
 * dados; fora do intervalo usa (1, 0, 0). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct Self {
    f32 x, y, z, w;         /* 0x00 */
    s32 id;                 /* 0x10 */
} Self;

extern Obj *D_003F7540;
extern char D_003E44A8[];
extern char D_003E44B8[];
extern char D_003E44C8[];
extern char D_003F97F8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0) gads_manager_create(); return D_003F7540;
}

static inline s32 rows(Str *a)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[20];
    char *p = (char *)o + e->delta;

    str_init(a, D_003E44A8);
    return ((s32 (*)(void *, Str *))e->fn)(p, a);
}

static inline const char *row_name(Str **pk, Str *tab, s32 i)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[24];
    char *p = (char *)o + e->delta;
    Str *a = tab;

    *pk = a;
    str_init(a, D_003E44A8);
    return ((const char *(*)(void *, Str *, s32))e->fn)(p, a, i);
}

static inline f32 query2(Str *a, const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str b, c;

    str_init(a, D_003E44A8);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, &b, &c);
}

static inline f32 query(const char *row, const char *col)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, D_003E44A8);
    str_init(&b, row);
    str_init(&c, col);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline void vset(Self *s, f32 x, f32 y, f32 z)
{
    s->x = x;
    s->y = y;
    s->z = z;
}

static inline const char *first(Self *s, Str **k, Str *tab, s32 idx)
{
    const char *name = row_name(k, tab, idx);

    s->x = query(name, D_003F97F8); asm("" : "=m"(D_003F7540) : "m"(s->x));
    return name;
}

Self *FUN_0027de38(Self *self, s32 id)
{
    s32 idx;
    Str key;
    Str tab;

    { s32 m = -1, z = 0; s32 ok;  idx = id; self->id = idx; ok = m < idx; idx = 0; if (ok != 0) idx = id; }
    if (idx < rows(&key)) {
        Str *pt;
        const char *name = first(self, &pt, &tab, idx);

        self->y = query2(pt, name, D_003E44B8); asm("" : "=m"(D_003F7540) : "m"(self->y));
        self->z = query2(pt, name, D_003E44C8);
    } else {
        vset(self, 1.0f, 0.0f, 0.0f);
    }
    self->w = 0.0f; asm("" : "=r"(self) : "0"(self), "m"(self->w));
    return self;
}
