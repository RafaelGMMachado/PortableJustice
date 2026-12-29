/* FUN_00111828: construtor de um objeto do cenario (base FUN_00188550). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b, c, d; } Key;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFM)(void *, Key *, Key *, Key *);
typedef struct Color { s16 r, g, b, a; } Color;

/* subobjeto ligado na grade por FUN_00173128 */
typedef struct Sub {
    s32 w0;                 /* 0x00 */
    s32 w4;                 /* 0x04 */
    s8 b8;                  /* 0x08 */
    s8 b9;                  /* 0x09 */
    Color c0;               /* 0x0A */
    Color c1;               /* 0x12 */
    s16 pad1A;
    f32 f1C;                /* 0x1C */
    f32 f20;                /* 0x20 */
    f32 f24;                /* 0x24 */
    f32 f28;                /* 0x28 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Sub;

typedef struct Entry {
    s32 a;
    s32 b;
    char pad8[0x14];
    s16 c;
    s16 pad1E;
} Entry;

typedef struct Anim {
    s32 n;                  /* 0x00 */
    s8 b4;
    s8 b5;                  /* 0x05 */
    s16 pad6;
    Entry e[1];             /* 0x08 */
} Anim;

typedef struct Obj {
    void *vt;               /* 0x000 */
    char pad4[0x54];
    char f58[0x30];         /* 0x058 */
    s8 f88;
    char pad89[3];
    s32 f8C;
    char pad90[0xC];
    s32 f9C;
    Sub sub;                /* 0x0A0 */
    char padD8[0];
} Obj;

extern char D_003B1960[];
extern char D_003C9D90[], D_003C9DA0[], D_003C9DB0[], D_003C9DC0[];
extern char D_003F6E68[];
extern struct { char **p; } D_003F7540;
extern void *D_003FC0B8;
extern void *D_003FC0BC;
#ifdef __mips__
asm(".extern D_003FC0B8, 4");
asm(".extern D_003FC0BC, 4");
#endif

extern void FUN_00106570(void *);
extern void gads_manager_create(void);
extern void FUN_00173128(void *);
extern void FUN_00173278(void *);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00181ce8(void *);
extern void GameObject_construct_00188550(void *, char *, V3 *, s32);
extern void GameObject_v20(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void GameObject_v16(void *, f32);
extern Key *string_key_make(Key *, char *);
extern void FUN_00258288(void *);
extern void StandardModel_construct_002bf378(void *);
extern s32 lib_sprintf(void *, void *, void *);

static inline void v3zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void set_pos(V3 *d, V3 v)
{
    *d = v;
}

static inline void sub_ctor(Sub *s, V3 p, f32 raio, s32 r, s32 g, s32 b, s32 a)
{
    v3zero(&s->pos);
    s->b9 = 0;
    s->pos = p;
    s->f1C = raio;
    s->f24 = raio;
    s->f20 = 1.0f / s->f1C;
    s->f28 = s->f20;
    s->f2C = s->f1C;
    s->c0.r = r;
    s->c0.g = g;
    s->c0.b = b;
    s->c0.a = a;
    s->c1.r = r;
    s->c1.g = g;
    s->c1.b = b;
    s->c1.a = a;
    s->b8 = 0;
    s->w0 = 0;
    s->w4 = 0;
    FUN_00173128(s);
}

static inline char **mgr(void)
{
    if (!D_003F7540.p)
        gads_manager_create();
    return D_003F7540.p;
}

static inline void *query(char *x, char *y, char *z)
{
    Key a, b, c;
    char **m = mgr();
    struct VE *e = (struct VE *)(*m + 0x60);
    char *self = (char *)m + e->d;

    string_key_make(&a, x);
    string_key_make(&b, y);
    string_key_make(&c, z);
    return ((PFM)e->f)(self, &a, &b, &c);
}

Obj *CheckPoint_construct(Obj *self, char *name, BYREF_PARAM(V3, pos), s32 i30)
{ BYREF_LOCAL(V3, pos)
    Sub *s = &self->sub;
    Anim *an = (Anim *)((char *)self + 0xDC);
    s32 n;
    Entry *e;
    f32 k;

    GameObject_construct_00188550(self, name, &pos, i30);
    self->vt = D_003B1960;
    StandardModel_construct_002bf378(self->f58);
    sub_ctor(s, pos, 0.0f, 0x8C, 0x8C, 0x12C, -0x10);
    an->n = 0;
    e = an->e;
    n = 0;
    do {
        e->a = 0;
        e->b = 0;
        e->c = 0;
        e++;
    } while (--n != -1);
    an->b5 = 1;
    GameObject_v20(self, 2);
    FUN_00258288(self);
    FUN_00181ce8(self);
    FUN_00173278(s);
    GameObject_v16(self, 1.0f);
    FUN_00106570(an);
    self->f8C = 0;
    self->f88 = 0;
    self->f9C = 0;
    *(s32 *)((char *)self + 0x104) = 0;

    {
        void *r = query(D_003C9D90, name, D_003C9DA0);
        char buf[0x100];

        lib_sprintf(buf, D_003F6E68, r);
        D_003FC0B8 = lump_get_entry(buf, D_003C9DB0, 1);
        D_003FC0BC = lump_get_entry(buf, D_003C9DC0, 1);
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x2020000400LL);
    return self;
}
