#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct Names { const char *p[8]; } Names;

extern Obj *D_003F7540;
extern s16 D_003A6628[];
extern Names D_003D5FF0;
extern char D_003D6010[];
extern char D_003F85C8[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *, const char *);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

static inline s32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    VE *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, table);
    string_key_make(&b, row);
    string_key_make(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

s16 FUN_001bf778(s32 i)
{
    Names names = D_003D5FF0;

    if (D_003A6628[i] == 0) {
        D_003A6628[i] = query(D_003D6010, D_003F85C8, names.p[i]);
    }
    return D_003A6628[i];
}
