#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern f32 lib_atoff(const char *s);
extern const char D_003FA298[];
extern const char D_003FA2A0[];

void FUN_00333c48(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x10];
    char *a, *b;
    f32 fa, fb;

    a = FUN_0033f840(&self->stack, b2);
    fb = 0.0f;
    fa = 0.0f;
    b = FUN_0033f840(&self->stack, b1);
    if (!lib_strcasecmp(a, D_003FA298))
        fa = 1.0f;
    else if (!lib_strcasecmp(a, D_003FA2A0))
        fa = 0.0f;
    else if (*a)
        fa = lib_atoff(a);
    if (!lib_strcasecmp(b, D_003FA298))
        fb = 1.0f;
    else if (!lib_strcasecmp(b, D_003FA2A0))
        fb = 0.0f;
    else if (*b)
        fb = lib_atoff(b);
    out[0] = __builtin_fabsf(fb - fa) < 0.001f ? '1' : '0';
    out[1] = 0;
    FUN_0033f7b0(&self->stack, out);
}
