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
typedef struct {
    char pad00[0x2C];
    char *title;  /* 0x2C */
} Bank;

asm(".extern D_003F9208, 8");
asm(".extern D_003F9230, 8");
extern char D_003E1F90[];
extern char D_006C7400[];
extern char D_003F9208[8];
extern char D_003F9230[8];
extern void FUN_00393d30(Handle *h, char *p);
extern Bank *FUN_00393d48(Handle *h);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern void FUN_0019d250(Name *n, char *suffix);
extern char *lib_strchr(char *s, s32 c);
extern void *lump_get_entry(char *group, char *name, s32 warn);
extern s32 FUN_001a43f8(void *res, void *self, f32 vol);
extern void debug_print(s32 level, char *fmt, ...);

static inline void name_make(Name *n, void *ctx, s32 id, char *suffix) {
    char *dot;

    FUN_0019d198(n, ctx, id);
    dot = lib_strchr(n->s, 0x2E);
    if (dot != 0) {
        *dot = 0;
    }
    FUN_0019d250(n, suffix);
}

s32 FUN_002626d0(void *ctx, Desc *d) {
    Handle h;
    Name group;
    Name name;
    void *res;
    char *title;
    char *fmt;

    h.p = 0;
    FUN_00393d30(&h, d->bank);
    if (h.p != 0) {
        name_make(&group, ctx, d->group, D_003F9208);
        name_make(&name, ctx, d->name, D_003F9230);
        res = lump_get_entry(FUN_0019d248(&group), FUN_0019d248(&name), 1);
        if (res != 0) {
            FUN_001a43f8(res, h.p ? h.p : D_006C7400, 1.0f);
        } else {
            fmt = D_003E1F90;
            title = FUN_00393d48(&h)->title;
            debug_print(4, fmt, title, FUN_0019d240(&group), FUN_0019d240(&name));
        }
    }
    return 0;
}
