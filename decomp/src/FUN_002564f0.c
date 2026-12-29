/* FUN_002564f0: le da configuracao o pacote, a malha e a textura do ator, carrega os recursos no modelo e ajusta
 * a altura do chao e as opcoes do modelo (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Str { s32 w[4]; } Str;

extern Obj *D_003F7540;
extern s32 D_003F7368;
extern char D_003E15A8[], D_003E15B8[], D_003E1620[], D_003E1668[], D_003E1680[], D_003E1698[];
extern char D_003F9178[], D_003F9190[], D_003F9198[], D_003F91A0[], D_003F91A8[], D_003F91B0[], D_003F91B8[];
extern u8 D_003F5A81[];

extern void gads_manager_create(void);
extern void string_key_make(Str *out, char *s);
extern void debug_print(s32 level, char *fmt, ...);
extern s32 lib_sprintf(char *, const char *, ...); /* sprintf */
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00187bd8(Obj *, void *);
extern f32 world_ground_height(s32, V3 *, f32);

/* os blocos dividem a mesma regiao da pilha, como no C++ original */
typedef union Frame {
    V3 pos;
    struct {
        Str k0, k1, k2;
        union {
            struct { char f0[0x80], f1[0x80], f2[0x80]; } n;
            struct { Str a0, a1, a2; } v;
        } u;
    } s;
} Frame;

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))_o->vt[n].f)((char *)_o + _o->vt[n].d); })

static inline Obj *config(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}

static inline char *config_get(char *section, char *name, char *key, Str *a, Str *b, Str *c)
{
    Obj *m = config();
    VE *e = &m->vt[12];
    char *t = (char *)m + e->d;

    string_key_make(a, section);
    string_key_make(b, name);
    string_key_make(c, key);
    return ((char *(*)(void *, Str *, Str *, Str *))e->f)(t, a, b, c);
}
static inline f32 config_f32(Str *a, Str *b, Str *c, char *name, char *key)
{
    Obj *m = config();
    VE *e = &m->vt[10];
    char *t = (char *)m + e->d;

    string_key_make(a, D_003E1668);
    string_key_make(b, name);
    string_key_make(c, key);
    return ((f32 (*)(void *, Str *, Str *, Str *))e->f)(t, a, b, c);
}
#define CONFIG_HAS(S1, S2, name, key) ({ \
    Obj *m = config(); \
    VE *e = &m->vt[15]; \
    char *t = (char *)m + e->d; \
    FUN_001a74d8(&l.s.k0, D_003E1668); \
    S1; \
    FUN_001a74d8(p1, name); \
    S2; \
    FUN_001a74d8(p2, key); \
    ((s32 (*)(void *, Str *, Str *, Str *))e->f)(t, &l.s.k0, p1, p2); \
})

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}
static inline void lower(char *s)
{
    for (; *s; s++)
        *s = low(*s);
}
#define MODEL(o) VC(Obj *, o, 39)
#define SETFLAG(k) { \
    Obj *m = MODEL(self); \
    VE *e = &m->vt[15]; \
    char *t = (char *)m + e->d; \
    ((void (*)(void *, u8))e->f)(t, VC(s32, MODEL(self), 14) | (k)); \
}

void FUN_002564f0(Obj *self, char *name)
{
    Frame l;
    Str *p1, *p2;
    char *pack = config_get(D_003E15A8, name, D_003E15B8, &l.s.k0, &l.s.k1, &l.s.k2);
    char *mesh = config_get(D_003E15A8, name, D_003F9190, &l.s.k0, &l.s.k1, &l.s.k2);
    char *tex = config_get(D_003E15A8, name, D_003F9198, &l.s.k0, &l.s.k1, &l.s.k2);

    debug_print(0x80, D_003E1620, name, pack ? pack : D_003F9178, mesh ? mesh : D_003F9178, tex ? tex : D_003F9178);
    if (pack && mesh && tex) {
        lib_sprintf(l.s.u.n.f0, D_003F91A0, pack, D_003F91A8);
        lib_sprintf(l.s.u.n.f1, D_003F91A0, mesh, D_003F91B0);
        lib_sprintf(l.s.u.n.f2, D_003F91A0, tex, D_003F91B8);
        lower(l.s.u.n.f1);
        lower(l.s.u.n.f2);
        lower(l.s.u.n.f0);
        {
            Obj *m = MODEL(self);
            VE *e = &m->vt[3];
            char *t = (char *)m + e->d;

            ((void (*)(void *, void *))e->f)(t, lump_get_entry(l.s.u.n.f0, l.s.u.n.f1, 1));
        }
        {
            Obj *m = MODEL(self);
            VE *e = &m->vt[5];
            char *t = (char *)m + e->d;

            ((void (*)(void *, void *))e->f)(t, lump_get_entry(l.s.u.n.f0, l.s.u.n.f2, 1));
        }
        FUN_00187bd8(self, VC(void *, MODEL(self), 2));
    }
    {
        Obj *m = MODEL(self);
        VE *e = &m->vt[17];
        char *t = (char *)m + e->d;

        l.pos = *VC(V3 *, self, 1);

        ((void (*)(void *, f32))e->f)(t, world_ground_height(D_003F7368, &l.pos, VC(f32, self, 5) * 0.5f));
    }
    if (CONFIG_HAS(p1 = &l.s.k1, p2 = &l.s.k2, name, D_003E1680)) {
        f32 v = config_f32(&l.s.u.v.a0, &l.s.u.v.a1, &l.s.u.v.a2, name, D_003E1680);

        if (v != 0.0f) {
            SETFLAG(2)
            {
                Obj *m = MODEL(self);

                ((void (*)(void *, f32))m->vt[19].f)((char *)m + m->vt[19].d, v);
            }
        }
    }
    if (CONFIG_HAS(, , name, D_003E1698))
        SETFLAG(4)
}
