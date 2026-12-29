/* FUN_0026f910: construtor de um objeto derivado de FUN_0026bb60 (projetil/efeito). Zera a transformacao e os vetores,
 * carrega ate dois sons cujos nomes vem do banco D_003F7540 e prepara quatro pontos. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Quat { s32 a, b, c, d; } Quat;

typedef struct Ent {
    void *vt0;              /* 0x000 */
    u8 p4[0x38 - 4];
    V3 pos;                 /* 0x038 */
    u8 p44[0x60 - 0x44];
    Any vt60;               /* 0x060 */
    u8 p64[0xE8 - 0x64];
    s8 fE8, fE9;            /* 0x0E8 */
    u8 pEA[0x10C - 0xEA];
    s32 f10C;               /* 0x10C */
    u8 p110[8];
    char m118[0x24];        /* 0x118 */
    char m13C[0x30];        /* 0x13C */
    f32 f16C, f170, f174;   /* 0x16C */
    char m178[0x10];        /* 0x178 */
    Quat q188;              /* 0x188 */
    V3 v198, v1A4, v1B0;    /* 0x198 */
    V3 pts[4];              /* 0x1BC */
    V3 v1EC, v1F8;          /* 0x1EC */
    void *snd1, *snd2;      /* 0x204 */
    s32 on[4];              /* 0x20C */
    s8 f21C;
} Ent;

extern struct { Any *p; } D_003F7540;
extern char D_003BD0C0[], D_003E36D8[], D_003E36E8[], D_003E3708[], D_003E36F8[];
extern char D_003F96B0[], D_003F96B8[];
extern u8 D_003F5A81[];

#ifdef __mips__
extern Ent *Breakable_construct(Ent *, char *, V3, s32);
#else
extern Ent *Breakable_construct(Ent *, char *, BYREF(V3), s32);
#endif
extern void *lib_memset(void *, s32, s32);
extern void FUN_00143018(f32 *, V3 *, s32);
extern void FUN_00143a00(Quat *, f32 *);
extern void FUN_00143ca0(void *, Quat *);
extern void FUN_00181df0(Ent *);
extern void FUN_00271660(Ent *);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern void lib_strcpy(char *, char *);
extern s32 lib_strlen(char *);
extern void lib_strcat(char *, char *);
extern void *lump_get_entry(char *, char *, s32);
#ifdef __mips__
extern void FUN_0017d850(void *, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#else
extern void FUN_0017d850(void *, long long, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#endif
extern void FUN_00142f98(f32 *, s32);
extern void FUN_0017e1f0(void *, s32, s32, V3 *, s32);
extern void FUN_001424a8(V3 *, f32 *, V3 *);
extern s64 actor_get_flags(Ent *);
extern void FUN_00188fd0(Ent *, s64);
extern void GameObject_v20(Ent *, s32);

static inline Any *get_db(void) {
    if (D_003F7540.p == 0) gads_manager_create();
    return D_003F7540.p;
}
#define HAS15(res, a, b, c, name, field) { \
    char *s_ = (char *)get_db(); \
    VEnt *e_ = &((Any *)s_)->vt[15]; \
    s_ += e_->delta; \
    FUN_001a74d8(a, D_003E36D8); \
    FUN_001a74d8(b, name); \
    FUN_001a74d8(c, field); \
    res = ((s32 (*)(void *, Key *, Key *, Key *))e_->fn)(s_, a, b, c); \
} 
static inline char *get12s(Key *a, Key *b, Key *c, char *name, char *field) {
    char *s = (char *)get_db();
    VEnt *e = &((Any *)s)->vt[12];
    s += e->delta;
    string_key_make(a, D_003E36D8);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((char *(*)(void *, Key *, Key *, Key *))e->fn)(s, a, b, c);
}
static inline void mclr(f32 *m) { lib_memset(m, 0, 0x30); }
static inline void *get2(Any *b) { VEnt *e = &b->vt[2]; return ((void *(*)(void *))e->fn)((char *)b + e->delta); }
static inline void mclr9(f32 *m) { lib_memset(m, 0, 0x24); }
static inline s32 lower_(s32 c) { return (D_003F5A81[c] & 1) ? c + 0x20 : c; }
static inline void lc(char *p) { *p = lower_((s8)*p); }
static inline void str_lower(char *s)
{
    s32 i;
    for (i = 0; i < lib_strlen(s); i++)
        s[i] = lower_((s8)s[i]);
}
static inline void v3muls(V3 *a, f32 k) { a->x *= k; a->y *= k; a->z *= k; }
/* O original recalcula o endereco de buf (sp+80) a cada volta, sem fundir com o do strcpy; depende do quadro. */
#ifdef __mips__
#define BUFPTR(p, buf) ((p) = sp_reg + 80)
#else
#define BUFPTR(p, buf) ((p) = (buf))
#endif
#ifdef __mips__
register char *sp_reg asm("$29");
#endif
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void quat0(Quat *q) { q->a = 0; q->b = 0; q->c = 0; q->d = 0; }

#ifdef __mips__
Ent *BreakableCar_construct(Ent *self, char *name, V3 pos, s16 ang, s32 x)
#else
Ent *BreakableCar_construct(Ent *self, char *name, BYREF_PARAM(V3, pos), s16 ang, s32 x)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    f32 m34[12];
    union { Key k; V3 v; } a;
    char buf[0x40];
    union { struct { Key b, c, d, e, f, g, h, i; } k; f32 m33[9]; } u;
    s32 o0, o1, o2, o3, o4, o5;
    s32 i;
    s32 r;
    s32 k;
    char *p;

#ifdef __mips__
    Breakable_construct(self, name, pos, x);
#else
    Breakable_construct(self, name, BYREF_ARG(pos), x);
#endif
    self->vt0 = D_003BD0C0;
    lib_memset(self->m118, 0, 0x24);
    lib_memset(self->m13C, 0, 0x30);
    quat0(&self->q188);
    v3zero(&self->v198);
    v3zero(&self->v1A4);
    v3zero(&self->v1B0);
    {
        V3 *p = self->pts;
        s32 n = 3;
        do { p->x = 0; p->y = 0; p->z = 0; p++; n--; } while (n != -1);
    }
    v3zero(&self->v1EC);
    v3zero(&self->v1F8);
    mclr(m34);
    self->fE9 = 0;
    a.v = self->pos;
    FUN_00143018(m34, &a.v, ang);
    FUN_00143a00(&self->q188, m34);
    FUN_00143ca0(self->m118, &self->q188);
    if (!self->fE8)
        FUN_00181df0(self);
    self->f16C = 1818.1817626953125f;
    self->v1A4.x = 2045.00634765625f;
    self->v1A4.y = 717.6299438476562f;
    self->v1A4.z = 2303.608154296875f;
    self->f170 = 0.0005499999970197678f;
    self->v1B0.x = 0.0004889960400760174f;
    self->v1B0.y = 0.001393475802615285f;
    self->v1B0.z = 0.00043410161742940545f;
    {
        s32 j;
        for (j = 0; j < 4; j++)
            self->on[j] = 1;
    }
    lib_memset(self->m178, 0, 0x10);
    self->f21C = 4;
    FUN_00271660(self);
    self->snd1 = 0;
    self->snd2 = 0;
    self->f174 = 0.0f;

    HAS15(r, &a.k, &u.k.b, &u.k.c, name, D_003E36E8);
    if (r) {
        lib_strcpy(buf, get12s(&u.k.d, &u.k.e, &u.k.f, name, D_003E36E8));
        for (i = 0; BUFPTR(p, buf), i < lib_strlen(p); i++) lc(&p[i]);

        lib_strcat(p, D_003F96B0);
        self->snd1 = lump_get_entry(D_003E36F8, p, 1);
        FUN_0017d850(self->snd1, -1, &o0, &o1, &o2, &o3, &o4, &o5);
        self->f174 = (f32)(o5 - o2) * 0.5f;
    }
    HAS15(r, &a.k, &u.k.b, &u.k.c, name, D_003E3708);
    if (r) {
        lib_strcpy(buf, get12s(&u.k.g, &u.k.h, &u.k.i, name, D_003E3708));
        for (i = 0; BUFPTR(p, buf), i < lib_strlen(p); i++) lc(&p[i]);

        lib_strcat(p, D_003F96B8);
        self->snd2 = lump_get_entry(D_003E36F8, p, 1);
    }

    mclr9(u.m33);
    v3zero(&a.v);
    FUN_00142f98(u.m33, 0x3FFF);
    for (k = 0; k < 4; k++) {
        void *p = get2(&self->vt60);

        FUN_0017e1f0(p, 0, k, &a.v, 0);
        FUN_001424a8(&self->pts[k], u.m33, &a.v);
        self->pts[k].z -= self->f174;
        v3muls(&self->pts[k], 1.0f / 39.0f);
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x2000);
    GameObject_v20(self, 4);
    self->f10C = 0;
    return self;
}
