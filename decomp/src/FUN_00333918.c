#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern f32 lib_atoff(const char *s);

void FUN_00333918(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x10];
    char *a, *b;
    f32 fa, fb;

    a = FUN_0033f840(&self->stack, b1);
    fa = 0.0f;
    fb = 0.0f;
    b = FUN_0033f840(&self->stack, b2);
    if (*a)
        fa = lib_atoff(a);
    if (*b)
        fb = lib_atoff(b);
    asm("" : : "f"(fb));
    out[0] = fb < fa ? '1' : '0';
    out[1] = 0;
    FUN_0033f7b0(&self->stack, out);
}
