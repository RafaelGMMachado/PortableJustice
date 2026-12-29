#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F91C0, 8");
asm(".extern D_003F91C8, 8");

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Key { s32 a, b; } __attribute__((aligned(16))) Key;
typedef struct Any { VE *vt; } Any;

extern Any *D_003F7540;
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern s32 FUN_001ae4a8(char *);
extern s32 lib_strcasecmp(char *, char *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern char D_003E15A8[], D_003E16E8[], D_003E16F8[];
extern char D_003F91C0[8], D_003F91C8[8], D_003F91D0[], D_003F91D8[], D_003F91E0[], D_003F91E8[], D_003F91F0[];

/* banco de parametros: tabela, nome do objeto e campo */
static inline char *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return (char *)D_003F7540;
}
#define DBGET(NAME, RET, N) \
static inline RET NAME(Key *a, Key *b, Key *c, char *name, char *field) \
{ \
    char *s = get_db(); \
    VE *e = &((Any *)s)->vt[N]; \
    s += e->d; \
    FUN_001a74d8(a, D_003E15A8); \
    FUN_001a74d8(b, name); \
    FUN_001a74d8(c, field); \
    return ((RET (*)(void *, Key *, Key *, Key *))e->f)(s, a, b, c); \
}
#define DBCALL(RET, N, S0, a, S1, b, S2, c, name, field) ({ \
    char *s = get_db(); \
    VE *e = &((Any *)s)->vt[N]; \
    s += e->d; \
    S0; \
    FUN_001a74d8(a, D_003E15A8); \
    S1; \
    FUN_001a74d8(b, name); \
    S2; \
    FUN_001a74d8(c, field); \
    ((RET (*)(void *, Key *, Key *, Key *))e->f)(s, a, b, c); \
})
#define db_has(name, field) DBCALL(s32, 15, , &k0, , p1, , p2, name, field)
/* a mesma consulta com o banco ja obtido */
static inline char *str_from(char *s, Key *a, Key *b, Key *c, char *name, char *field)
{
    VE *e = &((Any *)s)->vt[12];

    s += e->d;
    string_key_make(a, D_003E15A8);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((char *(*)(void *, Key *, Key *, Key *))e->f)(s, a, b, c);
}
DBGET(db_int, s32, 11)
DBGET(db_str, char *, 12)

void FUN_00257b98(Any *self, char *name)
{
    Key k0, k1, k2;
    Key a0, a1, a2;
    Key b0, b1, b2;
    Key c0, c1, c2;
    Key *p1, *p2;

    if (DBCALL(s32, 15, , &k0, p1 = &k1, p1, p2 = &k2, p2, name, D_003F91C0)) {
        Key *q0, *q1, *q2;
        f32 v = DBCALL(f32, 10, q0 = &a0, q0, q1 = &a1, q1, q2 = &a2, q2, name, D_003F91C0);
        VE *e = &self->vt[16];

        ((void (*)(void *, f32))e->f)((char *)self + e->d, v);
    }
    if (db_has(name, D_003F91C8)) {
        Key *q0, *q1, *q2;
        f32 v = DBCALL(f32, 10, q0 = &b0, q0, q1 = &b1, q1, q2 = &b2, q2, name, D_003F91C8);
        VE *e = &self->vt[6];

        ((void (*)(void *, f32))e->f)((char *)self + e->d, v);
    }
    if (db_has(name, D_003F91D0)) {
        VE *e = &self->vt[10];
        char *t = (char *)self + e->d;

        ((void (*)(void *, s32))e->f)(t, db_int(&c0, &c1, &c2, name, D_003F91D0));
    }
    if (db_has(name, D_003F91D8)) {
        VE *e = &self->vt[12];
        char *t = (char *)self + e->d;

        ((void (*)(void *, s32))e->f)(t, FUN_001ae4a8(db_str(&a0, &a1, &a2, name, D_003F91D8)));
    }
    if (db_has(name, D_003E16E8)) {
        VE *e = &self->vt[14];
        char *t = (char *)self + e->d;

        ((void (*)(void *, s32))e->f)(t, db_int(&a0, &a1, &a2, name, D_003E16E8));
    }
    if (db_has(name, D_003F91E0)) {
        char *db = get_db();
        s64 flag = (s64)0x8000 << 18;
        char *s = str_from(db, &a0, &a1, &a2, name, D_003F91E0);

        if (lib_strcasecmp(s, D_003F91E8) == 0)
            flag = (s64)0x8000 << 20;
        else if (lib_strcasecmp(s, D_003F91F0) == 0)
            flag = (s64)0x8000 << 21;
        else if (lib_strcasecmp(s, D_003E16F8) == 0)
            flag = (s64)0x8000 << 19;
        FUN_00188fd0(self, actor_get_flags(self) | flag);
    }
}
