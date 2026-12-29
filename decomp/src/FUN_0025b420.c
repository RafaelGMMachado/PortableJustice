#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

/* Toca o som de um objeto a partir de dois nomes de arquivo sem extensao; se nao achar, registra o erro (hipotese). */
typedef struct {
    char *p;
} __attribute__((aligned(16))) Handle;
typedef struct {
    char s[0x110];
} __attribute__((aligned(16))) Name;
typedef struct {
    char pad00[4];
    char *bank;   /* 0x04 */
    s32 group;    /* 0x08 */
    s32 name;     /* 0x0C */
} Desc;
/* entrada de vtable do g++ 2.95 */
typedef struct VEnt {
    short d;
    short i;
    void *f;
} VEnt;
typedef struct Owner {
    VEnt *vt;
} Owner;
typedef Owner *(*PFO)(void *);
typedef void (*PFR)(void *, void *);
typedef struct {
    VEnt *vt;
    char pad04[0x28];
    char *title;  /* 0x2C */
} Bank;

asm(".extern D_003F9208, 8");
asm(".extern D_003F9218, 8");
extern char D_003E18B8[];
extern char D_003F9208[8];
extern char D_003F9218[8];
extern void FUN_00393d30(Handle *h, char *p);
extern Bank *FUN_00393d48(Handle *h);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern void FUN_0019d250(Name *n, char *suffix);
extern char *lib_strchr(char *s, s32 c);
extern void *lump_get_entry(char *group, char *name, s32 warn);
extern void debug_print(s32 level, char *fmt, ...);

static inline Owner *bank_owner(Bank *b) {
    VEnt *e = &b->vt[39];
    return ((PFO)e->f)((char *)b + e->d);
}

static inline void bank_play(Owner *o, void *res) {
    VEnt *e = &o->vt[5];
    ((PFR)e->f)((char *)o + e->d, res);
}

static inline void name_make(Name *n, void *ctx, s32 id, char *suffix) {
    char *dot;

    FUN_0019d198(n, ctx, id);
    dot = lib_strchr(n->s, 0x2E);
    if (dot != 0) {
        *dot = 0;
    }
    FUN_0019d250(n, suffix);
}

s32 FUN_0025b420(void *ctx, Desc *d) {
    Handle h;
    Name group;
    Name name;
    void *res;
    char *title;
    char *fmt;

    h.p = 0;
    FUN_00393d30(&h, d->bank);
    name_make(&group, ctx, d->group, D_003F9208);
    name_make(&name, ctx, d->name, D_003F9218);
    if (h.p != 0) {
        res = lump_get_entry(FUN_0019d248(&group), FUN_0019d248(&name), 1);
        if (res != 0) {
            bank_play(bank_owner(FUN_00393d48(&h)), res);
        } else {
            fmt = D_003E18B8;
            title = FUN_00393d48(&h)->title;
            debug_print(4, fmt, title, FUN_0019d240(&group), FUN_0019d240(&name));
        }
    }
    return 0;
}
