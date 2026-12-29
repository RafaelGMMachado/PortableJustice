#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern f32 lib_atoff(const char *s);
extern f64 lib_fptodp(f32 v);
extern s32 lib_sprintf(char *out, const char *fmt, ...);
extern const char D_003FA268[];
extern const char D_003FA290[];

void FUN_00333780(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x80];
    char *a, *b;
    f32 fa, fb, r;
    s32 n;

    a = FUN_0033f840(&self->stack, b1);
    fa = 0.0001f;
    fb = 0.0f;
    b = FUN_0033f840(&self->stack, b2);
    if (*a)
        fa = lib_atoff(a);
    if (*b)
        fb = lib_atoff(b);
    r = EE_DIV(fb, fa);
    n = EE_INT(r);
    if (__builtin_fabsf(r - (f32)n) > 0.001f)
        lib_sprintf(out, D_003FA268, lib_fptodp(r));
    else
        lib_sprintf(out, D_003FA290, n);
    FUN_0033f7b0(&self->stack, out);
}
