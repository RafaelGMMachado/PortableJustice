/* Uma unica vez: consulta o banco de dados pelo nome do objeto e, se existir, cria o efeito
 * na posicao dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { f32 x, y, z; } V3;
typedef struct {
    VEnt *vt;
    u8 pad4[0x28];
    const char *name;
    u8 pad30[0xA0];
    V3 pos;
    u8 padDC[0x10];
    s32 done;
} Self;

extern Obj *D_003F7540;
extern char D_003E3490[];
extern char D_003F9688[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void *FUN_001846f0(const char *, V3 *, s32, s32);

typedef s32 (*HasFn)(void *, Str *, Str *, Str *);
typedef const char *(*NameFn)(void *, Str *, Str *, Str *);
typedef s32 (*AngleFn)(void *);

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

static inline const char *lookup(const char *name)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[12];
    char *p = (char *)o + e->delta;
    Str d, f, g;

    str_init(&d, D_003E3490);
    str_init(&f, name);
    str_init(&g, D_003F9688);
    return ((NameFn)e->fn)(p, &d, &f, &g);
}

void FUN_0026ef58(Self *self)
{
    if (self->done == 0) {
        s32 found;

        *&self->done = 1;
        {
            Str a, b, c;
            Obj *o = datamgr();
            VEnt *e = &o->vt[15];
            char *p = (char *)o + e->delta;

            string_key_make(&a, D_003E3490);
            string_key_make(&b, self->name);
            string_key_make(&c, D_003F9688);
            found = ((HasFn)e->fn)(p, &a, &b, &c);
        }
        if (found) {
            const char *name = self->name;
            const char *res;
            res = lookup(name);
            {
                V3 pos = self->pos;
                VEnt *e = &self->vt[3];

                FUN_001846f0(res, &pos, (s16)(((AngleFn)e->fn)((char *)self + e->delta) + 0x4000), 0);
            }
        }
    }
}
