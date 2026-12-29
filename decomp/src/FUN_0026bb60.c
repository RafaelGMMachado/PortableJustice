/* FUN_0026bb60: construtor de um personagem/objeto com varias bases (vtables em 0x60, 0x90, 0xA4, 0xDC). Le tabelas
 * do banco D_003F7540 pelo nome (D_003E3490) e pelo campo 0x2C. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Ent {
    void *vt0;              /* 0x000 */
    u8 p4[4];
    f32 f8;                 /* 0x008 */
    f32 fC;                 /* 0x00C */
    u8 p10[0x2C - 0x10];
    char *name;             /* 0x02C */
    u8 p30[0x58 - 0x30];
    s64 f58;                /* 0x058 */
    Any vt60;               /* 0x060 */
    u8 p64[0x90 - 0x64];
    u8 b90[0x14];           /* 0x090 */
    Any vtA4;               /* 0x0A4 */
    u8 pA8[0xBC - 0xA8];
    u8 bBC[0xC8 - 0xBC];    /* 0x0BC */
    s16 fC8, fCA, fCC, fCE; /* 0x0C8 */
    V3 fD0;                 /* 0x0D0 */
    Any vtDC;               /* 0x0DC */
    s32 fE0, fE4;
    s8 fE8, fE9;
    u8 pEA[2];
    s32 fEC, fF0, fF4, fF8, fFC, f100, f104, f108, f10C, f110;
} Ent;

extern struct { Any *p; } D_003F7540;
extern char D_003BCDD0[], D_003BC7D8[];
extern char D_003E3490[], D_003E34A0[], D_003E34B0[], D_003E34C0[], D_003E34D0[], D_003E34E8[], D_003E34F8[];
extern char D_003E3508[], D_003E3518[], D_003F9680[], D_003F9688[], D_003F9690[];

extern Ent *GameObject_construct_00188550(Ent *, s32, V3 *, s32);
extern void StandardModel_construct_002bf378(void *);
extern void StandardSlave_construct(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void *ICreature_construct_003941f0(void *);
extern void FUN_00181e88(Ent *);
extern void FUN_00258288(Ent *);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern s64 actor_get_flags(Ent *);
extern void FUN_00188fd0(Ent *, s64);
extern unsigned char StandardSlave_v4(void *);
extern void StandardSlave_v3(void *, s32);
extern void GameObject_v20(Ent *, s32);
extern s32 FUN_0017da20(s32, s32);
extern void FUN_0026f688(Ent *, s32, s32 *, s32 *);
extern void FUN_0026f2e8(Ent *, s32, s32);
extern s32 FUN_0019a250(void);
extern s8 FUN_00185330(s32, char *, s32);
extern void FUN_00181ce8(Ent *);
extern s32 GameObject_v9(Ent *);
extern void lib_sprintf(char *, char *, s32);
extern void lump_get(char *);
extern void FUN_0013bc30(Ent *, s32, s32, s32);

static inline Any *get_db(void) {
    if (D_003F7540.p == 0) gads_manager_create();
    return D_003F7540.p;
}

static inline s32 get11(Key *a, Key *b, Key *c, char *name, char *field) {
    char *s = (char *)get_db();
    VEnt *e = &((Any *)s)->vt[11];
    s += e->delta;
    string_key_make(a, D_003E3490);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((s32 (*)(void *, Key *, Key *, Key *))e->fn)(s, a, b, c);
}

static inline s32 get12(Key *a, Key *b, Key *c, char *name, char *field) {
    char *s = (char *)get_db();
    VEnt *e = &((Any *)s)->vt[12];
    s += e->delta;
    string_key_make(a, D_003E3490);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((s32 (*)(void *, Key *, Key *, Key *))e->fn)(s, a, b, c);
}

/* mesma consulta de get12; o valor e um nome (char *) */
static inline char *get12s(Key *a, Key *b, Key *c, char *name, char *field) {
    char *s = (char *)get_db();
    VEnt *e = &((Any *)s)->vt[12];
    s += e->delta;
    string_key_make(a, D_003E3490);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((char *(*)(void *, Key *, Key *, Key *))e->fn)(s, a, b, c);
}

static inline s32 get12k(Key *a, Key *b, Key *c, char *k0, char *k1, char *k2) {
    char *s = (char *)get_db();
    VEnt *e = &((Any *)s)->vt[12];
    s += e->delta;
    string_key_make(a, k0);
    string_key_make(b, k1);
    string_key_make(c, k2);
    return ((s32 (*)(void *, Key *, Key *, Key *))e->fn)(s, a, b, c);
}

static inline void fmtload(char *buf0, Key *a, Key *b, Key *c, char *r) {
    char *buf = buf0;
    lib_sprintf(buf, D_003F9690, get12k(a, b, c, D_003E3508, r, D_003E3518));
    lump_get(buf);
}

Ent *Breakable_construct(Ent *self, s32 arg1, BYREF_PARAM(V3, pos), s32 arg3) { BYREF_LOCAL(V3, pos)
    Key k10, k20, k30, k40, k50, k60, k70, k80, k90, kA0, kB0;
#ifdef __mips__
    s32 c0, c4, c8;
#else
    s32 c0, c4, c8 = 0;
#endif
    s32 r1, r2, r3, r4, r5;
    char *r6;
    s32 var_s2;
    s32 var_s6;
    VEnt *e;
    char *s;
    Any *bDC = &self->vtDC;
    Any *b60 = &self->vt60;
    Any *bA4 = &self->vtA4;
    void *b90 = self->b90;

    var_s2 = 0;
    GameObject_construct_00188550(self, arg1, &pos, arg3);
    self->f58 = 0;
    self->vt0 = D_003BCDD0;
    StandardModel_construct_002bf378(b60);
    StandardSlave_construct(b90);
    StandardExternalForce_construct_002b6ba8(bA4);
    StandardEffects_construct_002bf958(self->bBC);
    self->fD0.x = 0;
    {
        V3 *q = &self->fD0;
        q->y = 0;
        q->z = 0;
    }
    ICreature_construct_003941f0(bDC);
    self->vtDC.vt = (VEnt *)D_003BC7D8;
    ((s32 *)bDC)[1] = 0;
    ((s32 *)bDC)[2] = 0;
    self->fEC = 0;
    self->fFC = 0;
    self->f100 = 0;
    self->f108 = 0;
    FUN_00181e88(self);
    e = &self->vtDC.vt[10];
    ((void (*)(void *, f32))e->fn)((char *)bDC + e->delta, 50.0f);
    e = &self->vtDC.vt[8];
    ((void (*)(void *, f32))e->fn)((char *)bDC + e->delta, 50.0f);
    FUN_00258288(self);

    {
        VEnt *e; char *s;
        s = (char *)get_db();
        e = &((Any *)s)->vt[18];
        s += e->delta;
        string_key_make(&k10, D_003E3490);
        string_key_make(&k20, self->name);
        if (((s32 (*)(void *, Key *, Key *))e->fn)(s, &k10, &k20)) {
            var_s2 = get11(&k30, &k40, &k50, self->name, D_003E34A0) != 0;
        }
    }
    if (var_s2) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x180000400);
    } else {
        FUN_00188fd0(self, actor_get_flags(self) | 0x180002400);
    }
    StandardSlave_v3(b90, (StandardSlave_v4(b90) | 4) & 0xFF);
    GameObject_v20(self, 8);
    e = &self->vt60.vt[9];
    ((void (*)(void *, s32))e->fn)((char *)b60 + e->delta, 0);
    self->fD0 = pos;
    self->fCA = 0;
    self->fC8 = 2;
    e = &self->vtDC.vt[9];
    r1 = (s32)((f32 (*)(void *))e->fn)((char *)bDC + e->delta);
    self->fE9 = 0;
    r1 >>= 1;
    self->fCC = r1;
    self->fCE = r1;

    {
        VEnt *e; char *s;
        s = (char *)get_db();
        e = &((Any *)s)->vt[18];
        s += e->delta;
        string_key_make(&k10, D_003E3490);
        string_key_make(&k20, self->name);
        if (((s32 (*)(void *, Key *, Key *))e->fn)(s, &k10, &k20)) {
            r2 = get11(&k60, &k70, &k80, self->name, D_003E34B0);
            self->fE9 = r2;
            if ((s8)r2 >= 6) self->fE9 = 5;
            if (self->fE9 < 0) self->fE9 = 0;
        }
    }
    var_s2 = 0;
    e = &self->vt60.vt[2];
    r3 = FUN_0017da20(((s32 (*)(void *))e->fn)((char *)b60 + e->delta), 3) != 0;
    self->fF4 = 0;
    self->fF0 = r3;

    {
        VEnt *e; char *s;
        s = (char *)get_db();
        e = &((Any *)s)->vt[18];
        s += e->delta;
        string_key_make(&k10, D_003E3490);
        string_key_make(&k20, self->name);
        if (((s32 (*)(void *, Key *, Key *))e->fn)(s, &k10, &k20)) {
            var_s2 = get11(&k30, &k40, &k50, self->name, D_003E34C0) != 0;
        }
    }
    self->fF8 = var_s2;
    if (self->fF0) {
        {
            VEnt *e; char *s;
            s = (char *)get_db();
            e = &((Any *)s)->vt[18];
            s += e->delta;
            string_key_make(&k10, D_003E3490);
            string_key_make(&k20, self->name);
            if (((s32 (*)(void *, Key *, Key *))e->fn)(s, &k10, &k20)) {
                r4 = get12(&k30, &k40, &k50, self->name, D_003E34D0);
                if (r4) {
                    FUN_0026f688(self, r4, &c0, &c4);
                    FUN_0026f2e8(self, c0, c4);
                }
            }
        }
    }
    self->fE8 = 0;
    if (FUN_0019a250() == 0) {
        r5 = FUN_00185330(arg3, D_003F9680, 0);
        self->fE8 = r5;
        if ((s8)r5 >= 4) self->fE8 = 3;
        if (self->fE8 != 0) {
            FUN_00181ce8(self);
            if (self->fE8 >= 2) FUN_00188fd0(self, actor_get_flags(self) | 0x4000000);
        }
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x800);
    if (GameObject_v9(self) <= 0) {
        var_s6 = 0;
        {
            VEnt *e; char *s;
            s = (char *)get_db();
            e = &((Any *)s)->vt[7];
            s += e->delta;
            string_key_make(&k10, D_003E34E8);
            string_key_make(&k20, self->name);
            string_key_make(&k30, D_003E34F8);
            if (((s32 (*)(void *, Key *, Key *, Key *, s32 *))e->fn)(s, &k10, &k20, &k30, &c8)) {
                var_s6 = c8 == 1;
            }
        }
        if (!var_s6) goto skip1000;
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
skip1000:
    self->f110 = c8 == 1;
    if (self->fC > 110.0f) FUN_00188fd0(self, actor_get_flags(self) & ~0x400);
    if (self->f8 > 100.0f) self->f100 = 1;
    self->f104 = 0;

    {
        VEnt *e; char *s;
        s = (char *)get_db();
        e = &((Any *)s)->vt[15];
        s += e->delta;
        string_key_make(&k10, D_003E3490);
        string_key_make(&k20, self->name);
        string_key_make(&k30, D_003F9688);
        if (((s32 (*)(void *, Key *, Key *, Key *))e->fn)(s, &k10, &k20, &k30)) {
            r6 = get12s(&k40, &k50, &k60, self->name, D_003F9688);
            fmtload((char *)&k40, &k90, &kA0, &kB0, r6);
        }
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
    FUN_0013bc30(self, 1, 1, 1);
    FUN_00188fd0(self, actor_get_flags(self) & ~0x200000);
    self->f10C = 1;
    {
        VEnt *g = &self->vtA4.vt[11];
        VEnt *st = &self->vtA4.vt[12];
        char *so = (char *)bA4 + st->delta;
        s32 v = ((s32 (*)(void *))g->fn)((char *)bA4 + g->delta);
        ((void (*)(void *, s32))st->fn)(so, (v | 2) & 0xFF);
    }
    return self;
}
