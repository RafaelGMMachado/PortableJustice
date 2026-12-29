/* Le do banco de dados a vida do objeto e a aplica (maxima e atual). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern char D_003E15A8[];
extern char D_003E16D8[];
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

typedef s32 (*HasFn)(void *, Str *, Str *, Str *);
typedef f32 (*NumFn)(void *, Str *, Str *, Str *);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline Obj *stats(Obj *o)
{
    VEnt *e = &o->vt[41];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_num(Obj *o, s32 n, f32 v)
{
    VEnt *e = &o->vt[n];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

void FUN_002579d8(Obj *self, const char *name)
{
    s32 found;

    {
        Str a, b, c;
        Obj *o = datamgr();
        VEnt *e = &o->vt[15];
        char *p = (char *)o + e->delta;

        string_key_make(&a, D_003E15A8);
        string_key_make(&b, name);
        string_key_make(&c, D_003E16D8);
        found = ((HasFn)e->fn)(p, &a, &b, &c);
    }
    if (found) {
        Str a, b, c;
        f32 v;
        Obj *o = datamgr();
        VEnt *e = &o->vt[10];
        char *p = (char *)o + e->delta;

        string_key_make(&a, D_003E15A8);
        string_key_make(&b, name);
        string_key_make(&c, D_003E16D8);
        v = ((NumFn)e->fn)(p, &a, &b, &c);
        set_num(stats(self), 10, v);
        set_num(stats(self), 8, v);
    }
}
