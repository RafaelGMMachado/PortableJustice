#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;
typedef struct {
    u64 a : 1;
    u64 b : 1;
    u64 c : 4;
    u64 d : 4;
    u64 e : 1;
} Bits;
typedef struct {
    u32 a : 1;
    u32 b : 1;
    u32 c : 4;
    u32 d : 4;
    u32 e : 1;
    u32 pad;
} Bits32;

typedef struct {
    void *vt;
    char p0[0x54];
    Bits32 bits;
    char p1[0x1C];
    char f7C[8];
    char f84[8];
    s32 f8C;
    f32 f90;
    f32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s16 *fAC;
    s16 *fB0;
    s16 *fB4;
    void *fB8;
    void *fBC;
    s8 fC0;
} Obj;

extern void GameObject_construct_00188550(Obj *, s32, BYREF(V3), s32);
extern void handle_set(void **, void *);
extern void FUN_00181ce8(Obj *);
extern void lib_memset(void *, s32, s32);
extern f32 FUN_00185458(s32, char *, s32);
extern void GameObject_v6(Obj *, f32);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern s32 FUN_00185588(s32, char *, s32);
extern s32 FUN_00185330(s32, char *, s32);
extern s16 *lump_get_entry(char *, char *, s32);
extern void FUN_00273760(Obj *);

extern char D_003BD238[];
extern char D_003F96C8[];
extern char D_003F96D0[];
extern char D_003E3818[];
extern char D_003E3828[];
extern char D_003E3838[];
extern char D_003E3848[];
extern char D_003E3858[];
extern char D_003E3868[];
extern char D_003E3878[];
extern char D_003E3888[];

static inline f32 fmax_(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void handle_init(void **h) {
    *h = 0;
    handle_set(h, 0);
}

static inline s32 *mx1(s32 *a, s32 *b) { if (*a < *b) return b; return a; }
static inline s32 *mn1(s32 *a, s32 *b) { if (*b < *a) return b; return a; }
static inline void setc(Obj *o, u32 c) { ((Bits *)&o->bits)->c = c; }
static inline u32 clamp3(s32 *lo, s32 v, s32 hi) { return *mn1(mx1(lo, &v), &hi); }

Obj *ButtonPressMiniGame_construct(Obj *self, s32 a1, BYREF_PARAM(V3, pos), s32 cfg) { BYREF_LOCAL(V3, pos)
    f32 f;

    GameObject_construct_00188550(self, a1, BYREF_ARG(pos), cfg);
    self->bits.a = 0;
    self->bits.b = 0;
    self->bits.c = 0;
    self->bits.d = 0;
    self->bits.e = 1;
    self->f8C = 0;
    self->vt = D_003BD238;
    handle_init(&self->fB8);
    handle_init(&self->fBC);
    self->fC0 = 0;
    FUN_00181ce8(self);
    lib_memset(self->f7C, 0, 8);
    lib_memset(self->f84, -1, 8);
    GameObject_v6(self, fmax_(24.0f, FUN_00185458(cfg, D_003F96C8, 0)));
    FUN_00188fd0(self, actor_get_flags(self) | 0x2000000200ULL);
    self->fA0 = FUN_00185588(cfg, D_003E3818, 0);
    self->fA4 = FUN_00185588(cfg, D_003E3828, 0);
    {
        s32 lo = 0;
        s32 v = FUN_00185330(cfg, D_003E3838, 0);
        setc(self, clamp3(&lo, v, 8));
    }
    f = FUN_00185458(cfg, D_003F96D0, 0);
    self->fAC = lump_get_entry(D_003E3848, D_003E3858, 1);
    self->f94 = *self->fAC;
    self->f90 = self->f94 / (f * 60.0f);
    self->fB0 = lump_get_entry(D_003E3848, D_003E3868, 1);
    {
        s16 *p = lump_get_entry(D_003E3848, D_003E3878, 1);

        self->fA8 = 0;
        self->fB4 = p;
    }
    self->fA8 = FUN_00185588(cfg, D_003E3888, 0);
    self->f98 = 0;
    self->f9C = 1;
    FUN_00273760(self);
    return self;
}
