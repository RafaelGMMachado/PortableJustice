/* FUN_001c0d30: construtor do heroi jogavel (996 instrucoes). 0 diferencas no watch_diff (-Os -G8);
 * o build byte a byte ainda nao confirmou. Notas: FUN_001c0d30.notas.md. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef int s64 __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta, index; void (*fn)(); } VEnt;

typedef struct Sub41C {
    struct Sub41C *next, *prev;
    u8 b8, b9;
    s16 hA, hC, hE, h10, h12, h14, h16, h18;
    f32 range, inv, range2, inv2;
    s32 x2C;
} Sub41C;

typedef struct { s32 x0, x4; u8 b8, b9; char pa[0x26]; V3 v30; } Sub458;
typedef struct { s32 x0, x4; char pad8[0x14]; s16 h1C; s16 pad1E; } Elem4AC;
typedef struct { s32 x0; u8 b4, b5; s16 pad6; Elem4AC e[1]; } Sub4A4;
typedef struct { char pad[0xC]; char *vt; s32 x10; } Sub4D4;
typedef struct { char pad[0xC]; VEnt *vt; } Obj72C;
typedef struct { s32 x0; s32 i4; char pad8[0xC]; f32 f14; s16 h18; s16 pad1A; f32 f1C; s16 h20; } Anim;

typedef struct {
    s32 hero;           /* 0x00 */
    char pad4[5];
    s8 b9;              /* 0x09 */
    char padA[6];
    f32 f10;            /* 0x10 */
    char pad14[0x1C];
    f32 f30, f34;       /* 0x30 */
    char pad38[8];
    s16 h40, h42;       /* 0x40 */
    char pad44[4];
    f32 f48;            /* 0x48 */
    char pad4C[0x20];
    void *x6C;          /* 0x6C */
    char pad70[9];
    u8 b79;             /* 0x79 */
    char pad7A[0x3E];
} Player;               /* 0xB8 */

typedef struct {
    void *vt0; /* 0x0 */
    s16 h4; /* 0x4 */
    char p0[0x2];
    f32 f8; /* 0x8 */
    char p1[0x4];
    u8 b10; /* 0x10 */
    char p2[0x7];
    f32 f18; /* 0x18 */
    f32 f1C; /* 0x1C */
    char p3[0x18];
    V3 v38; /* 0x38 */
    char p4[0x14];
    void *x58; /* 0x58 */
    char p5[0x10];
    s32 x6C; /* 0x6C */
    char p6[0x8];
    f32 f78; /* 0x78 */
    char p7[0x2C];
    char xA8[4]; /* 0xA8 */
    char p8[0x110];
    s32 x1BC[5]; /* 0x1BC */
    char p9[0x90];
    char **tab; /* 0x260 */
    char p10[0x4];
    VEnt *vt268; /* 0x268 */
    char p11[0xFC];
    s32 idx; /* 0x368 */
    u8 b36C; /* 0x36C */
    char p12[0x3];
    s32 x370; /* 0x370 */
    s32 x374; /* 0x374 */
    u8 b378; /* 0x378 */
    char p13[0xD];
    u8 b386; /* 0x386 */
    u8 b387; /* 0x387 */
    u8 b388; /* 0x388 */
    char p14[0x3];
    s32 x38C; /* 0x38C */
    s32 x390; /* 0x390 */
    s32 x394; /* 0x394 */
    s32 x398; /* 0x398 */
    s32 x39C; /* 0x39C */
    u8 b3A0; /* 0x3A0 */
    char p15[0x3];
    s32 x3A4; /* 0x3A4 */
    char p16[0x14];
    s32 x3BC; /* 0x3BC */
    s16 h3C0; /* 0x3C0 */
    char p17[0x2];
    s16 h3C4; /* 0x3C4 */
    s16 h3C6; /* 0x3C6 */
    s16 h3C8; /* 0x3C8 */
    char p18[0x2];
    s32 x3CC; /* 0x3CC */
    s16 h3D0; /* 0x3D0 */
    s16 h3D2; /* 0x3D2 */
    s16 h3D4; /* 0x3D4 */
    s16 h3D6; /* 0x3D6 */
    s16 h3D8; /* 0x3D8 */
    char p19[0x2];
    s32 x3DC; /* 0x3DC */
    s32 x3E0; /* 0x3E0 */
    s32 x3E4; /* 0x3E4 */
    s32 x3E8; /* 0x3E8 */
    s32 x3EC; /* 0x3EC */
    s32 x3F0; /* 0x3F0 */
    s32 x3F4; /* 0x3F4 */
    char p20[0x4];
    s32 x3FC; /* 0x3FC */
    s32 x400; /* 0x400 */
    s16 h404; /* 0x404 */
    u8 b406; /* 0x406 */
    u8 b407; /* 0x407 */
    s32 x408; /* 0x408 */
    s32 x40C; /* 0x40C */
    s32 x410; /* 0x410 */
    s32 x414; /* 0x414 */
    char p21[0x4];
    Sub41C s41C; /* 0x41C */
    V3 v44C; /* 0x44C */
    Sub458 s458; /* 0x458 */
    s32 x494; /* 0x494 */
    u8 b498; /* 0x498 */
    char p22[0x3];
    s32 x49C; /* 0x49C */
    void *x4A0; /* 0x4A0 */
    Sub4A4 s4A4; /* 0x4A4 */
    char p23[0x4];
    s32 x4D0; /* 0x4D0 */
    Sub4D4 s4D4; /* 0x4D4 */
    char p24[0x244];
    Obj72C *obj[0x13]; /* 0x72C */
    s32 x778; /* 0x778 */
    s32 x77C; /* 0x77C */
    s32 x780; /* 0x780 */
    s32 x784; /* 0x784 */
    s32 x788; /* 0x788 */
    s32 x78C; /* 0x78C */
    s32 x790; /* 0x790 */
    s32 x794; /* 0x794 */
    s32 x798; /* 0x798 */
    char p25[0x88];
    s32 x824; /* 0x824 */
    s32 x828; /* 0x828 */
    char p26[0x4];
    s32 x830; /* 0x830 */
} Self;

extern char D_003B6750[], D_003B67D8[], D_003B7FF0[], D_003D7478[], D_003D7498[], D_003D74B0[];
extern char D_003D74E0[], D_003D74F8[], D_003D7518[], D_003D7528[], D_003D7538[];
extern char D_003F87B0[], D_003F87B8[], D_003F87C0[], D_003F87C8[], D_003F87D0[];
extern char D_004C0120[], D_003A6638[];
extern char **D_003A9BE0[];
typedef struct { char *name[6]; } Row;
extern Row D_003A9C20[];
extern Player D_006C2D60[];
extern char *D_003F8614;
extern s32 D_003F7368, D_003F85F0[1], D_003F8608;
typedef struct { s32 v; } Flags;
extern Flags D_003FAA60;
asm(".extern D_003F8614, 4");
asm(".extern D_003F85F0, 4");
asm(".extern D_003F8608, 4");

void Creature_construct_00273fd0(Self *, char *, V3 *, s32, char **, s32, char *, f32);
void FUN_00173128(Sub41C *);
void FUN_00173278(Sub41C *);
void PlayerState_construct_0038d2a8(Sub4D4 *);
void PlayerStateAttack_construct_001cdc90(void *), PlayerStateHitReact_construct_0038d2c0(void *), PlayerStateKnockDown_construct_0038d2f8(void *), PlayerStateKnockBack_construct_0038d3a0(void *);
void PlayerStateGetUp_construct_0038d368(void *), PlayerStateJumping_construct_001d6640(void *), PlayerStateJumpAutoHit_construct_0038d428(void *), PlayerStateFlying_construct_0038d470(void *);
void PlayerStateFlyStop_construct_0038d4a8(void *), PlayerStateFalling_construct_001d3348(void *), PlayerStateLanding_construct_001d99f8(void *), PlayerStateDeath_construct_0038d330(void *);
void PlayerStateBlocking_construct_0038d3f0(void *), PlayerStateLiftObject_construct_0038d4e0(void *), PlayerStateLiftSwingable_construct_0038d538(void *), PlayerStateTemp_construct_0038d5b8(void *);
void PlayerStateCasting_construct_001d2370(void *), PlayerStateMiniGame_construct_0038d580(void *), StandardMaster_construct_002b8218(void *);
void lib_memset(void *, s32, s32);
void GameObject_v6(Self *, f32);
s32 lib_strlen(char *);
void lib_strncpy(char *, char *, s32);
void lib_strcat(char *, char *);
double lib_fptodp(f32);
void debug_print(s32, char *, ...);
s32 FUN_001c0750(s32, s32, V3 *, s16);
void *FUN_0017c778(s32);
void *FUN_00196dc0(void *, s32, f32, f32, f32, f32);
void FUN_00197608(void *, s32, f32 *, f32);
char *lump_get_entry(char *, char *, s32);
s64 actor_get_flags(Self *);
void FUN_00188fd0(Self *, s64);
void FUN_00350a48(char *);
void FUN_001cd5e8(Self *);
f32 FUN_001b5610(s32, V3 *, f32);
typedef struct { VEnt *vt; } M268;
void FUN_001d4a80(void *);
void FUN_001cd4b0(s32, s32);
void FUN_00106570(void *);
void FUN_001c31a8(s32);
void FUN_00181ce8(Self *);
s32 FUN_001f6970(Self *, s32);
void players_refresh_lists(void);
void *FUN_00296300(void);
void message_queue_add(void *, s32, char *, char *, s32, s32);
void FUN_001111e0(char *, s32);
void FUN_00162fe8(s32, s32);
void FUN_001ccea8(s32, s32);
void FUN_001bf668(s32);
void FUN_001c77d8(Player *);
void FUN_0012ea48(Self *, s16, s16, s16, s16, f32, f32, f32, f32, f32);
void FUN_0019eff8(Self *);
s32 lib_strstr(char *, char *);
void *FUN_001bf978(char *, s32, s32, s32);
s32 FUN_00176b68(void *);
void FUN_00169960(s32, s32);

static inline void v3_zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline void v3_set(Sub41C *s, V3 *d, V3 v) { v3_zero(d); s->b9 = 0; *d = v; }
static inline void set_range(Sub41C *s, f32 r) { s->range = r; s->inv = 1.0f / (r * r); }

static inline void sub41C_init(Sub41C *s)
{
    s->hA = 0xBC; s->hC = 0xBC; s->hE = 0xBC; s->h10 = -0x40; s->h12 = 0xBC; s->h14 = 0xBC;
    s->h16 = 0xBC; s->h18 = -0x40;
    set_range(s, 300.0f);
    s->range2 = 300.0f; s->inv2 = 1.0f / (300.0f * 300.0f);
    s->x2C = 0;
    s->b8 = 0;
    s->next = 0;
    s->prev = 0;
    FUN_00173128(s);
}

static inline void s458_init(Sub458 *s)
{
    s->x0 = 0;
    s->x4 = 0;
    v3_zero(&s->v30);
    s->b8 = 0;
    s->b9 = 0;
}

static inline void s4D4_init(Sub4D4 *s)
{
    PlayerState_construct_0038d2a8(s);
    s->vt = D_003B7FF0;
    s->x10 = 0;
}

static inline void sub4A4_init(Sub4A4 *s)
{
    s->x0 = 0;
    {
        Elem4AC *p = s->e;
        int i;
        for (i = 0; i != -1; i--) {
            p->x0 = 0;
            p->x4 = 0;
            p->h1C = 0;
            p++;
        }
    }
    s->b5 = 1;
}

#define OBJ268(e) ((char *)m + (e)->delta)
static inline s32 vcall0(Self *self, M268 *m, s32 n)
{
    VEnt *e = &self->vt268[n];
    return ((s32 (*)())e->fn)(OBJ268(e));
}

#define SET_ANIM(off, v, a, b) \
    if (*(Anim **)(self->tab + (off) / 4)) { \
        (*(Anim **)(self->tab + (off) / 4))->h18 = v; \
        (*(Anim **)(self->tab + (off) / 4))->h20 = v; \
        (*(Anim **)(self->tab + (off) / 4))->f14 = a; \
        (*(Anim **)(self->tab + (off) / 4))->f1C = b; \
    }
#define ANIM(off) (*(Anim **)(self->tab + (off) / 4))
#define SET_ANIM2(off, a) \
    if (ANIM(off)) { \
        ANIM(off)->h18 = 0x10; \
        ANIM(off)->f14 = a; \
        { Anim *e = ANIM(off); e->h20 = 0x20; e->f1C = (f32)(e->i4 - 6) * (1.0f / 60.0f); } \
    }
#define SET_ANIM3(off) \
    if (ANIM(off)) { \
        ANIM(off)->h18 = 0x10; \
        { Anim *e = ANIM(off); e->f14 = (f32)e->i4 * 0.5f / 60.0f; } \
    }

Self *Player_construct_001c0d30(Self *self, BYREF_PARAM(V3, pos), s16 arg2, s32 idx)
{ BYREF_LOCAL(V3, pos)
    char *q;
    Player *pl;
    s32 hero;
    s32 i;

    Creature_construct_00273fd0(self, D_003F87B8, &pos, arg2, D_003A9BE0[D_006C2D60[idx].hero], 0, D_003A6638, 13.0f);
    self->x58 = D_003B6750;
    self->vt0 = D_003B67D8;
    self->x408 = 0;
    self->x40C = 0;
    self->x410 = 0;
    self->x414 = 0;
    v3_set(&self->s41C, &self->v44C, pos);
    sub41C_init(&self->s41C);
    s458_init(&self->s458);
    sub4A4_init(&self->s4A4);
    s4D4_init(&self->s4D4);
    q = (char *)self + 0x5F8;
    PlayerStateAttack_construct_001cdc90((char *)self + 0x4E8);
    PlayerStateHitReact_construct_0038d2c0((char *)self + 0x548);
    PlayerStateKnockDown_construct_0038d2f8((char *)self + 0x558);
    PlayerStateKnockBack_construct_0038d3a0((char *)self + 0x568);
    PlayerStateGetUp_construct_0038d368((char *)self + 0x598);
    PlayerStateJumping_construct_001d6640((char *)self + 0x5AC);
    PlayerStateJumpAutoHit_construct_0038d428((char *)self + 0x5DC);
    PlayerStateFlying_construct_0038d470(q);
    PlayerStateFlyStop_construct_0038d4a8((char *)self + 0x610);
    PlayerStateFalling_construct_001d3348((char *)self + 0x620);
    PlayerStateLanding_construct_001d99f8((char *)self + 0x640);
    PlayerStateDeath_construct_0038d330((char *)self + 0x658);
    PlayerStateBlocking_construct_0038d3f0((char *)self + 0x670);
    PlayerStateLiftObject_construct_0038d4e0((char *)self + 0x684);
    PlayerStateLiftSwingable_construct_0038d538((char *)self + 0x6BC);
    PlayerStateTemp_construct_0038d5b8((char *)self + 0x6E8);
    PlayerStateCasting_construct_001d2370((char *)self + 0x6F8);
    PlayerStateMiniGame_construct_0038d580((char *)self + 0x71C);
    self->x778 = 0;
    StandardMaster_construct_002b8218((char *)self + 0x79C);
    self->x824 = 0;
    self->x830 = 0;
    self->x3E0 = 0;
    self->x3E4 = 0;
    self->x3E8 = 0;
    self->x3EC = 0;
    self->x3F0 = 0;
    self->x3F4 = 0;
    self->x3FC = 0;
    self->x400 = 0;
    self->h404 = 0;
    {
    char buf1[0x20];
    char buf2[0x20];
    f32 v[2];
    lib_memset(buf1, 0, 0x20);
    lib_memset(buf2, 0, 0x20);
    self->b407 = 1;
    GameObject_v6(self, 12.0f);
    self->b10 = 0x30;
    pl = &D_006C2D60[idx];
    hero = pl->hero;
    self->idx = idx;
    D_003F8614 = *D_003A9BE0[hero];
    {
        s32 n = lib_strlen(D_003F8614) - 3;
        lib_strncpy(buf1, D_003F8614, n);
        lib_strcat(buf1, D_003F87B0);
        lib_strncpy(buf2, D_003F8614, n);
        lib_strcat(buf2, D_003F87C0);
    }
    switch (hero) {
    case 0: case 1: case 3: case 5: case 7: case 8: case 11: case 13:
        self->b498 = 2;
        break;
    case 2: case 4: case 9: case 12: case 14:
        self->b498 = 0;
        self->b407 &= 0xFE;
        break;
    case 6:
        self->b498 = 0;
        break;
    case 10:
        self->b498 = 1;
        self->b407 &= 0xFE;
        break;
    }
    {
        char *fmt = D_003D7478;
        V3 *v = &self->v38;
        double a = lib_fptodp(v->x);
        double b = lib_fptodp(v->y);
        double c = lib_fptodp(v->z);
        debug_print(2, fmt, a, b, c);
    }
    self->x3BC = -1;
    if (hero == 0xB)
        self->b10 = 0x48;
    if (!(D_003FAA60.v & 0x24800000)) {
        FUN_00173278(&self->s41C);
    } else {
        self->s41C.range = 252.0f;
        self->s41C.inv = 1.0f / (252.0f * 252.0f);
        if (D_003FAA60.v & 0x800000) {
            self->s41C.hA >>= 1;
            self->s41C.hC >>= 1;
            self->s41C.hE >>= 1;
            self->s41C.h10 >>= 1;
        }
    }
    self->x494 = 0;
    self->x49C = FUN_001c0750(*(s32 *)&D_003F8614, hero, &self->v38, self->h4);
    if (hero == 3) {
        void *p = FUN_00196dc0(FUN_0017c778(0x80), 100, 30.0f, 96.0f, 100.0f, 0.0f);
        self->x4A0 = p;
        v[1] = 0.0f;
        v[0] = 1.0f;
        FUN_00197608(p, 4, v, 5.0f);
    } else {
        self->x4A0 = 0;
    }
    debug_print(2, D_003D7498);
    {
    M268 *m = (M268 *)&self->vt268;
    {
        VEnt *e = &self->vt268[3];
        char *o = OBJ268(e);
        e->fn(o, lump_get_entry(D_003F8614, buf1, 1));
    }
    {
        VEnt *e = &self->vt268[5];
        char *o = OBJ268(e);
        e->fn(o, lump_get_entry(D_003F8614, buf2, 1));
    }
    self->x77C = vcall0(self, m, 2);
    self->x780 = vcall0(self, m, 4);
    debug_print(2, D_003D74B0);
    FUN_00188fd0(self, actor_get_flags(self) | 0x04100000);
    FUN_00350a48(D_003D74E0);
    pl->x6C = self;
    self->f78 = 1.5f;
    {
        s32 k;
        for (k = 0; k < 5; k++)
            self->x1BC[k] = 0;
    }
    self->b36C = 0;
    self->b387 = 0;
    self->b388 = 0;
    self->x374 = 0;
    self->b3A0 = 0;
    self->b378 = 0;
    self->h3C4 = 0;
    self->h3C6 = 0;
    self->h3C8 = 0;
    self->x3CC = 0;
    self->h3D0 = 0;
    self->h3D4 = 0;
    self->h3D2 = 0;
    self->h3D8 = 0;
    self->b386 = 0;
    self->h3C0 = 0;
    self->x370 = 0;
    self->x3DC = 0;
    self->b406 = 0;
    self->x3A4 = 0;
    self->x4D0 = 0;
    self->x38C = 0;
    self->h3D6 = -1;
    FUN_001cd5e8(self);
    {
    s32 j;
    for (j = 0; j < 0x13; j++) {
        Obj72C *o = self->obj[j];
        VEnt *e = &o->vt[4];
        e->fn((char *)o + e->delta, self);
    }
    }
    {
        VEnt *e = &self->vt268[17];
        char *o = OBJ268(e);
        f32 r, a = 6.0f, b = self->f8 * 0.5f;
#ifdef __mips__
        asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
        r = a < b ? b : a;
#endif
        {
            V3 tv = self->v38;
            ((void (*)(char *, f32))e->fn)(o, FUN_001b5610(D_003F7368, &tv, r));
        }
    }
    self->x784 = 0;
    if (pl->b9) {
        self->x784 = 8;
        pl->b9 = 0;
        FUN_001d4a80((char *)self + 0x5F8);
        if (D_006C2D60[self->idx].hero == 2) {
            VEnt *e = &self->vt268[8];
            self->x6C = 1;
            if ((((s32 (*)())e->fn)(OBJ268(e), 2) ^ 1) & 1)
                self->b10 *= 2;
            e = &self->vt268[9];
            e->fn(OBJ268(e), 1);
        }
    }
    }
    if (D_003FAA60.v & 0x400) {
        self->x784 = 8;
        FUN_001d4a80((char *)self + 0x5F8);
        FUN_001cd4b0(self->idx, 0);
    }
    {
        Obj72C *o = self->obj[self->x784];
        VEnt *e = &o->vt[1];
        e->fn((char *)o + e->delta);
    }
    self->x790 = 0;
    self->x794 = 0;
    self->x828 = 0;
    self->x788 = -1;
    self->x78C = -1;
    self->x798 = -1;
    FUN_00106570(self->xA8);
    FUN_001c31a8(self->idx);
    FUN_00181ce8(self);
    SET_ANIM(0x1C, 1, 0.25f, 0.75f)
    SET_ANIM(0x124, 1, 0.25f, 0.75f)
    SET_ANIM(0x154, 1, 0.25f, 0.75f)
    SET_ANIM(0x24, 4, 0.45f, 0.95f)
    SET_ANIM(0x15C, 4, 0.45f, 0.95f)
    SET_ANIM(0x3C, 1, 0.25f, 0.75f)
    if (ANIM(0x104)) {
        ANIM(0x104)->h18 = 0x10;
        ANIM(0x104)->f14 = 0.416f;
    }
    SET_ANIM2(0x114, 0.05f)
    SET_ANIM3(0x10C)
    SET_ANIM2(0x12C, 0.33f)
    SET_ANIM2(0x2B4, 0.33f)
    SET_ANIM3(0x13C)
    SET_ANIM2(0x17C, 0.31f)
    SET_ANIM2(0x2F4, 0.31f)
    self->x830 = FUN_001f6970(self, hero);
    self->f1C = self->f18 = self->f8;
    pl->b79 = 0;
    players_refresh_lists();
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 20));
    debug_print(2, D_003D74F8, self->idx);
    if (self->idx == 0) {
        if (!(D_003F8608 & 2))
            message_queue_add(FUN_00296300(), 0xA8C, D_003D7518, D_003D7528, 0, 0);
        if ((D_003F8608 ^ 1) & 1)
            message_queue_add(FUN_00296300(), 0xE10, D_003D7538, D_003F87C8, 0, 1);
    }
    self->x390 = 0;
    self->x394 = -1;
    self->x398 = -1;
    self->x39C = -10;
    if (D_003F85F0[0])
        FUN_001111e0(D_004C0120, 1);
    FUN_00162fe8(self->idx, 0);
    FUN_001ccea8(self->idx, hero);
    FUN_001bf668(self->idx);
    FUN_001c77d8(pl);
    FUN_0012ea48(self, pl->h40, pl->h40, pl->h42, pl->h42, pl->f10 / 540.0f, pl->f30, pl->f48 / 240.0f, pl->f34, -1.0f);
    FUN_0019eff8(self);
    for (i = 1; D_003A9C20[hero].name[i]; ) {
        char *name = D_003A9C20[hero].name[i];
        if (lib_strstr(name, D_003F87D0)) {
            FUN_00169960(self->idx, FUN_00176b68(FUN_001bf978(name, hero, 1, 0)));
            break;
        }
        i++;
    }
    FUN_00188fd0(self, actor_get_flags(self) | 0x20001000);
    }
    return self;
}
