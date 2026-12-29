/* Sorteia um nivel (1..4) a partir do banco de dados e cria o efeito escolhido pelo tipo na
 * posicao do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0xA8]; s32 level; } Effect;

extern Obj *D_003F7540;
extern char D_003E3368[];
extern char D_003E3378[];
extern char D_003E3388[];
extern char D_003E3398[];
extern char D_003E33A8[];
extern char D_003E33B8[];
extern char D_003E33D0[];
extern char D_003E33E0[];
extern char D_003E33F0[];
extern char D_003E3400[];
extern char D_003F9648[];
extern char D_00575A21[];
extern u32 D_003F7278;

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 FUN_00188b10(Obj *o, const char *key, s32 def);
extern Obj *FUN_001846f0(const char *name, V3 *pos, s32 a, s32 b);
extern void *lib_dynamic_cast(void *from, void *to, s32 pub, char *addr, void *sub, void *p);
extern void BoostProp_type(void);
extern void GameObject_type(void);
extern void *lump_get_entry(void *mgr, const char *name, s32 a);
extern void FUN_001a43f8(void *mgr, Effect *e, f32 v);

typedef s32 (*HasFn)(void *, Str *, Str *, Str *);
typedef s32 (*NumFn)(void *, Str *, Str *, Str *);
typedef V3 *(*PosFn)(void *);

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

static inline s32 lookup(void)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str d, f, g;

    str_init(&d, D_003E3368);
    str_init(&f, D_00575A21);
    str_init(&g, D_003E3378);
    return ((NumFn)e->fn)(p, &d, &f, &g);
}

static inline s32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline Effect *cast(Obj *h)
{
    VEnt *vt;

    if (h == 0)
        return 0;
    vt = h->vt;
    return lib_dynamic_cast(vt->fn, (void *)BoostProp_type, 1, (char *)h + vt->delta, (void *)GameObject_type, h);
}

static inline s32 clamp(s32 x, s32 lo, s32 hi)
{
    return x > hi ? hi : (x < lo ? lo : x);
}

Effect *FUN_0026b5b0(u32 type, Obj *self)
{
    s32 count;
    s32 base;
    s32 level;
    s32 n;
    const char *name;
    union { Str s; V3 v; } u;

    if (self != 0) {
    count = 1;
    {
        s32 found;
        {
            Str b, c;
            Obj *o = datamgr();
            VEnt *e = &o->vt[15];
            char *p = (char *)o + e->delta;

            string_key_make(&u.s, D_003E3368);
            string_key_make(&b, D_00575A21);
            string_key_make(&c, D_003E3378);
            found = ((HasFn)e->fn)(p, &u.s, &b, &c);
        }
        if (found)
            count = lookup();
    }
    base = FUN_00188b10(self, D_003E3388, 0);
    if (count >= 2)
        n = rnd() % (count - 1) + 1;
    else
        n = 1;
    n += base;
    level = clamp(n, 1, 4);
    switch (type) {
    case 0:
        name = D_003E3398;
        break;
    case 2:
        name = D_003E33B8;
        break;
    case 3:
        name = D_003E33D0;
        break;
    case 4:
        name = D_003E33E0;
        break;
    case 5:
        name = D_003E33F0;
        break;
    default:
        name = D_003E33A8;
        break;
    }
    {
        VEnt *e = &self->vt[1];
        Effect *fx;

        u.v = *((PosFn)e->fn)((char *)self + e->delta);
        fx = cast(FUN_001846f0(name, &u.v, 0, 0));

        fx->level = level - 1;
        FUN_001a43f8(lump_get_entry(D_003F9648, D_003E3400, 1), fx, 1.0f);
        return fx;
    }
    }
    return 0;
}
