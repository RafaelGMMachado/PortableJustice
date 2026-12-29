/* Resolve um token de texto do script ($btn, $sref, $getpd, ...). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct O { s32 x0; s32 x4; void *vt; } __attribute__((aligned(16)));
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct {
    char *text;            /* 0x000 */
    char *def;             /* 0x004 */
    u16 name[0x80];        /* 0x008 */
    u16 arg[4][0x80];      /* 0x108 */
    u8 argc;               /* 0x508 */
} Args;

struct VArg { s16 delta; s16 index; u16 *(*fn)(void *, s32); };
typedef struct { struct VArg *vt; } Self;

struct VStr { s16 delta; s16 index; s32 (*fn)(void *, const char *, u16 *, s32, const char *); };
typedef struct { struct VStr *vt; } Table;

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct { struct VEnt *vt; } Db;
typedef s32 (*HasFn)(void *, Str *, Str *, Str *);
typedef f32 (*GetFn)(void *, Str *, Str *, Str *);

struct Hero { s32 id; s8 level; u8 pad5[7]; f32 health; u8 pad10[0x34]; f32 energy; u8 pad48[0x70]; };
struct Powers { u8 pad[0x5AC]; };
extern struct Hero D_006C2D60[];
extern struct Powers D_006C1DF8[];
extern const char *D_003A9DE8[];
extern Db *D_003F7540;
extern Table *D_003F81D0;
extern s32 D_003FA22C, D_003FA23C, D_003FA240, D_003FA244;
extern s32 D_003FACC4, D_003FACCC, D_003FACD4, D_003FACD8, D_003FACDC;
extern u16 D_0069DE60[0x80];
extern char D_0069DF60[0x80];

extern char D_003D3F00[], D_003D3F10[], D_003D3F60[], D_003D3FA0[], D_003D3FC0[], D_003D4010[], D_003D4020[];
extern char D_003D4068[], D_003D40C0[], D_003D40E0[], D_003D40F0[], D_003D4110[], D_003D4140[], D_003D4160[];
extern char D_003D41A8[], D_003D41B8[], D_003D41C8[], D_003D41D8[];
extern char D_003F8088[], D_003F80A0[], D_003F80A8[], D_003F80B0[], D_003F80B8[], D_003F80C0[], D_003F80C8[];
extern char D_003F80D0[], D_003F80D8[], D_003F80E0[], D_003F80E8[], D_003F80F0[], D_003F80F8[], D_003F8100[];
extern char D_003F8108[], D_003F8110[], D_003F8118[], D_003F8120[], D_003F8128[], D_003F8130[], D_003F8138[];
extern char D_003F8148[], D_003F8150[], D_003F8158[], D_003F8160[], D_003F8168[], D_003F8170[], D_003F8178[];
extern u16 D_003F8140[];
extern char D_003F8180[], D_003F8188[], D_003F8190[];

extern s32 FUN_00148848(const u16 *a, const char *b);
extern void FUN_00148630(char *d, u16 *s);
extern void FUN_00148600(u16 *d, const char *s);
extern void FUN_001485d0(u16 *d, u16 *s);
extern s32 FUN_001a7368(u16 *s, s32 *out);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_atoi(const char *s);
extern void *lib_memset(void *d, s32 c, s32 n);
extern u32 lib_strlen(const char *s);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern s32 lib_strncasecmp(const char *a, const char *b, s32 n);
extern s32 lib_sprintf(char *d, const char *fmt, ...);
extern void debug_print(s32 a, const char *fmt, ...);
extern char *FUN_00380ef8(void *p);
extern s32 *level_script_get(void);
extern struct O *ScriptFileHelper_construct(struct O *o, char *a);
extern void ScriptFileHelper_destroy(struct O *o, s32 flags);
extern s32 ScriptFileHelper_v6(struct O *o, const char *key, s32 *out);
extern u8 FUN_001aa6a8(s32 hero, s32 power);
extern s32 FUN_001cd0f0(s32 player);
extern f32 FUN_001ac028(u8 a, u8 hero, char *key, char *cat, const char *name);
extern f32 FUN_001bea20(void *p, s32 a, s32 b, s32 power, u8 level);
extern f32 FUN_001aac60(s32 hero, s32 power, u8 level);
extern f32 FUN_001ab070(s32 hero, s32 power, u8 level);
extern f32 FUN_001ac9b0(s32 hero, s32 power, u8 level);
extern f32 FUN_001aba20(s32 hero, char *cat, s32 power, u8 level);
extern f32 FUN_001ab698(s32 hero, char *key, char *cat, s32 power, u8 level);
extern f32 FUN_001ab838(s32 hero, char *key, char *cat, s32 power, u8 level);
extern f64 lib_fptodp(f32 x);
extern void FUN_001abf78(void);
extern void FUN_001abfd0(void);
extern void string_manager_create(void);
extern void gads_manager_create(void);

static inline Db *db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline Table *table(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline s32 parsePlayer(u16 *s, s32 *out)
{
    u32 v;
    if (s == 0)
        return 0;
    if (!FUN_001a7368(s, &v) || v >= 2)
        return 0;
    *out = v;
    return 1;
}

static inline f32 dbGet(const char *key, const char *name, const char *hero, Str *a, Str *b, Str *c)
{
    Db *d = db();
    struct VEnt *e = &d->vt[10];
    void *self = (char *)d + e->delta;
    string_key_make(a, key);
    string_key_make(b, name);
    string_key_make(c, hero);
    return ((GetFn)e->fn)(self, a, b, c);
}

typedef union {
    struct { struct O o; char key[0x100]; } v;
    struct { char key[0x110]; char def[0x100]; u16 wide[0x200]; } s;
    struct { char key[0x20]; char cat[0x20]; char num[0x10]; char pow[0x10]; Str k, n, h, a, b, c; } p;
} Frame;

/* Bonus de dano/custo do personagem. E macro, e sem do/while(0): como funcao inline ou com laco em volta a
 * alocacao de registradores e o alinhamento dos rotulos mudam. INC e literal nos dois usos, para o jogo
 * fundir as caudas depois da alocacao. */
#define BONUS(INC) { \
    Db *d = db(); \
    struct VEnt *e = d->vt; \
    Str *pk, *pn, *ph; \
    d = (Db *)((char *)d + e[15].delta); \
    e += 15; \
    pk = &f.p.k; \
    FUN_001a74d8(pk, f.p.key); \
    pn = &f.p.n; \
    FUN_001a74d8(pn, INC); \
    ph = &f.p.h; \
    FUN_001a74d8(ph, *pname); \
    if (((HasFn)e->fn)(d, pk, pn, ph)) \
        value += value * (dbGet(f.p.key, INC, *pname, &f.p.a, &f.p.b, &f.p.c) * (D_006C2D60[player].level - 1)); \
}
u16 *FUN_001a84e8(Self *self, Args *a)
{
    Frame f;
    if (FUN_00148848(a->name, D_003D3F00) == 0) {
        s32 val;

        ScriptFileHelper_construct(&f.v.o, FUN_00380ef8(level_script_get()));
        FUN_00148630(f.v.key, a->arg[0]);
        if (ScriptFileHelper_v6(&f.v.o, f.v.key, &val))
            lib_sprintf(D_0069DF60, D_003F80A0, val);
        else
            lib_sprintf(D_0069DF60, D_003F80A8, f.v.key);
        ScriptFileHelper_destroy(&f.v.o, 2);
    } else if (FUN_00148848(a->name, D_003F80B0) == 0) {
        u16 *s;
        if (a->argc != 1) {
            debug_print(0x800, D_003D3F10);
            debug_print(0x800, D_003D3F60);
            return 0;
        }
        s = a->arg[0];
        if (FUN_00148848(s, D_003F80B8) == 0) {
            D_0069DF60[0] = -0x77;
            D_0069DF60[1] = 0;
        } else if (FUN_00148848(s, D_003F80C0) == 0) {
            D_0069DF60[0] = -0x7D;
            D_0069DF60[1] = 0;
        } else if (FUN_00148848(s, D_003F80C8) == 0) {
            D_0069DF60[0] = -0x7B;
            D_0069DF60[1] = 0;
        } else if (FUN_00148848(s, D_003F80D0) == 0) {
            D_0069DF60[0] = -0x7C;
            D_0069DF60[1] = 0;
        } else if (FUN_00148848(s, D_003F80D8) == 0) {
            D_0069DF60[0] = -0x7A;
            D_0069DF60[1] = 0;
        } else if (FUN_00148848(s, D_003F80E0) == 0) {
            lib_sprintf(D_0069DF60, D_003F80E8, D_003FACD8);
        } else if (FUN_00148848(s, D_003F80F0) == 0) {
            lib_sprintf(D_0069DF60, D_003F80E8, D_003FACDC);
        } else if (FUN_00148848(s, D_003F80F8) == 0) {
            lib_sprintf(D_0069DF60, D_003F80E8, D_003FACD4);
        } else if (FUN_00148848(s, D_003F8100) == 0) {
            lib_sprintf(D_0069DF60, D_003F80E8, D_003FACCC);
        } else if (FUN_00148848(s, D_003F8108) == 0) {
            lib_sprintf(D_0069DF60, D_003F80E8, D_003FACC4);
        } else if (s[0] == 'r') {
            D_0069DF60[1] = 0;
            switch (s[1]) {
            case 'u': D_0069DF60[0] = 0x7C; break;
            case 'l': D_0069DF60[0] = 0x7D; break;
            case 'r': D_0069DF60[0] = 0x7B; break;
            case 'd': D_0069DF60[0] = 0x7E; break;
            case '1':
            case 's': D_0069DF60[0] = -0x7B; break;
            case '2': D_0069DF60[0] = -0x7A; break;
            case '3': D_0069DF60[0] = -0x79; break;
            default: D_0069DF60[0] = 0x3F; break;
            }
        } else if (s[0] == 'l') {
            D_0069DF60[1] = 0;
            switch (s[1]) {
            case 'u': D_0069DF60[0] = -0x7F; break;
            case 'l': D_0069DF60[0] = 0x7F; break;
            case 'r': D_0069DF60[0] = -0x80; break;
            case 'd': D_0069DF60[0] = -0x7E; break;
            case '1': D_0069DF60[0] = -0x7D; break;
            case '2': D_0069DF60[0] = -0x7C; break;
            case '3': D_0069DF60[0] = -0x78; break;
            default: D_0069DF60[0] = 0x3F; break;
            }
        } else {
            debug_print(0x800, D_003D3FA0, s);
            debug_print(0x800, D_003D3FC0);
            return 0;
        }
    } else if (FUN_00148848(a->name, D_003D4010) == 0) {
        s32 p;
        if (!parsePlayer(a->arg[0], &p))
            return 0;
        lib_sprintf(D_0069DF60, D_003F80A0, (s32)D_006C2D60[p].health);
    } else if (FUN_00148848(a->name, D_003F8110) == 0) {
        const char *def;
        Table *t;
        struct VStr *e;

        if (a->argc < 1 || a->argc > 2) {
            debug_print(0x800, D_003D4020, a->argc);
            return 0;
        }
        FUN_00148630(f.s.key, a->arg[0]);
        def = a->def;
        if (a->argc == 2) {
            FUN_00148630(f.s.def, a->arg[1]);
            def = f.s.def;
        }
        t = table();
        e = &t->vt[4];
        if (e->fn((char *)t + e->delta, f.s.key, f.s.wide, 0x1FF, def) == 0) {
            debug_print(0x800, D_003D4068, f.s.key, a->argc == 1 ? D_003F8118 : D_003F8088, def,
                         a->argc == 1 ? D_003F8120 : D_003F8088);
            return 0;
        }
        debug_print(0x800000, D_003D40C0, f.s.wide, f.s.key);
        FUN_001485d0(D_0069DE60, f.s.wide);
        return D_0069DE60;
    } else if (FUN_00148848(a->name, D_003D40E0) == 0) {
        debug_print(0x40000, D_003D40F0, D_003FA244);
        lib_sprintf(D_0069DF60, D_003F80A0, D_003FA244);
    } else if (FUN_00148848(a->name, D_003F8128) == 0) {
        u16 *s = a->arg[0];
        debug_print(0x40000, D_003D4110, D_003FA23C, D_003FA240);
        if (FUN_00148848(s, D_003F8130) == 0) {
            debug_print(0x40000, D_003D4140);
            lib_sprintf(D_0069DF60, D_003F80A0, D_003FA240);
        } else {
            lib_sprintf(D_0069DF60, D_003F80A0, D_003FA23C);
        }
    } else if (FUN_00148848(a->name, D_003F8138) == 0) {
        s32 mode;
        s32 type;
        s32 hero;
        s32 player;
        s32 power;
        s32 count;
        u8 level;
        f32 value;

        if (a->argc != 4) {
            debug_print(0x800, D_003D4160, a->argc);
            return 0;
        }
        lib_memset(f.p.num, 0, 3);
        *(u16 *)f.p.key = D_003F8140[0];
        f.p.key[2] = ((char *)D_003F8140)[2];
        mode = 0;
        type = 0;
        FUN_00148630(f.p.key + 2, a->arg[0]);
        FUN_001a7368(a->arg[1], &mode);
        FUN_00148630(f.p.cat, a->arg[2]);
        FUN_001a7368(a->arg[3], &type);
        f.p.num[0] = a->text[3];
        if (lib_strlen(a->text) >= 8)
            f.p.num[1] = a->text[4];
        hero = lib_atoi(f.p.num);
        player = D_006C2D60[0].id != hero;
        f.p.pow[0] = hero < 10 ? a->text[4] : a->text[5];
        f.p.pow[1] = 0;
        power = lib_atoi(f.p.pow) - 1;
        count = FUN_001cd0f0(player);
        level = FUN_001aa6a8(hero, power);
        if (mode == 1)
            level++;
        else if (mode == 2)
            FUN_001abf78();
        if (power < count) {
            const char **pname = &D_003A9DE8[level];

            value = FUN_001ac028(0, hero, f.p.key, f.p.cat, *pname);
            if (lib_strcasecmp(f.p.cat, D_003F8148) == 0 || lib_strcasecmp(f.p.cat, D_003F8150) == 0)
                BONUS(D_003D41A8)
            else if (lib_strcasecmp(f.p.cat, D_003F8158) == 0)
                BONUS(D_003D41B8)
        } else if (power == count) {
            if (lib_strcasecmp(f.p.cat, D_003F8160) == 0)
                value = FUN_001bea20(&D_006C1DF8[player], 0, 1, power, level);
            else if (lib_strcasecmp(f.p.cat, D_003F8168) == 0)
                value = FUN_001bea20(&D_006C1DF8[player], 1, 2, power, level);
            else if (lib_strcasecmp(f.p.cat, D_003F8170) == 0)
                value = FUN_001ac9b0(hero, power, level);
            else
                value = FUN_001aba20(hero, f.p.cat, power, level);
        } else if (power == count + 1) {
            value = FUN_001aac60(hero, power, level);
        } else if (power == count + 2) {
            value = FUN_001ab070(hero, power, level);
        } else if (lib_strncasecmp(f.p.cat, D_003D41C8, 10) == 0) {
            value = FUN_001ab698(hero, f.p.key, f.p.cat, power, level);
        } else {
            value = FUN_001ab838(hero, f.p.key, f.p.cat, power, level);
        }
        if (type == 0)
            lib_sprintf(D_0069DF60, D_003F80A0, (s32)(value + 0.5f));
        else if (type == 1)
            lib_sprintf(D_0069DF60, D_003F8178, lib_fptodp(value));
        else
            lib_sprintf(D_0069DF60, D_003F8180, lib_fptodp(value * 100.0f));
        if (mode == 2)
            FUN_001abfd0();
    } else if (FUN_00148848(a->name, D_003F8188) == 0) {
        lib_sprintf(D_0069DF60, D_003F80A0, D_003FA22C + 1);
    } else if (FUN_00148848(a->name, D_003D41D8) == 0) {
        s32 p;
        if (!parsePlayer(a->arg[0], &p))
            return 0;
        lib_sprintf(D_0069DF60, D_003F80A0, (s32)D_006C2D60[p].energy);
    } else if (FUN_00148848(a->name, D_003F8190) == 0) {
        s32 n;
        struct VArg *e;
        if (!FUN_001a7368(a->arg[0], &n))
            return 0;
        e = &self->vt[7];
        return e->fn((char *)self + e->delta, n);
    } else {
        return 0;
    }
    FUN_00148600(D_0069DE60, D_0069DF60);
    return D_0069DE60;
}
