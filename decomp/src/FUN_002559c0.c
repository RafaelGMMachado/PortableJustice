#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })

extern s32 lib_fixunssfsi(f32);
typedef struct Key { s32 a, b; } __attribute__((aligned(16))) Key;
typedef struct Any { VE *vt; } Any;

extern Any *D_003F7540;
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern char D_003E1528[], D_003E1538[], D_003E1548[], D_003E1558[], D_003E1568[], D_003E1578[], D_003E1588[], D_003E1598[];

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
    FUN_001a74d8(a, D_003E1528); \
    FUN_001a74d8(b, name); \
    FUN_001a74d8(c, field); \
    return ((RET (*)(void *, Key *, Key *, Key *))e->f)(s, a, b, c); \
}
#define DBHAS(a, S1, S2, name, field) ({ \
    char *s = get_db(); \
    VE *e = &((Any *)s)->vt[15]; \
    s += e->d; \
    FUN_001a74d8(a, D_003E1528); \
    S1; \
    FUN_001a74d8(p1, name); \
    S2; \
    FUN_001a74d8(p2, field); \
    ((s32 (*)(void *, Key *, Key *, Key *))e->f)(s, a, p1, p2); \
})
#define db_has(a, z1, z2, name, field) DBHAS(a, , , name, field)
DBGET(db_int, s32, 11)
DBGET(db_f32, f32, 10)

#define SETF_(H, N_, F_, a, b, c) \
    if (H) { \
        VE *e = &((Any *)o)->vt[N_]; \
        char *t = (char *)o + e->d; \
        ((void (*)(void *, f32))e->f)(t, db_f32(a, b, c, name, F_) * 12.0f); \
    }
#define SETF(N_, F_, a, b, c) SETF_(db_has(&k0, 0, 0, name, F_), N_, F_, a, b, c)

void FUN_002559c0(Any *self, char *name)
{
    Key k0, k1, k2;
    Key a0, a1, a2;
    Key b0, b1, b2;
    Any *o;
    Key *p1, *p2;

    {
        void *m = VC(void *, self, 0x120);

        o = VC(void *, m, 0x68);
    }
    SETF_(DBHAS(&k0, p1 = &k1, p2 = &k2, name, D_003E1538), 4, D_003E1538, &a0, &a1, &a2)
    SETF(6, D_003E1548, &b0, &b1, &b2)
    if (db_has(&k0, 0, 0, name, D_003E1558)) {
        u16 v = db_int(&a0, &a1, &a2, name, D_003E1558) * 91;
        VE *e = &o->vt[8];

        ((void (*)(void *, u16))e->f)((char *)o + e->d, v);
    }
    SETF(10, D_003E1568, &a0, &a1, &a2)
    SETF(14, D_003E1578, &a0, &a1, &a2)
    SETF(16, D_003E1588, &a0, &a1, &a2)
    if (db_has(&k0, 0, 0, name, D_003E1598)) {
        VE *e = &o->vt[20];
        char *t = (char *)o + e->d;

        ((void (*)(void *, s8))e->f)(t, db_int(&a0, &a1, &a2, name, D_003E1598));
    }
}
