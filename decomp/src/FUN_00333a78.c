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
extern s32 lib_atoi(const char *s);
extern const char D_003FA298[];

void FUN_00333a78(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x10];
    char *a, *b;
    s32 fb = 0, fa = 0;

    a = FUN_0033f840(&self->stack, b1);
    b = FUN_0033f840(&self->stack, b2);
    if (!lib_strcasecmp(b, D_003FA298) || lib_atoi(b) > 0)
        fb = 1;
    if (!lib_strcasecmp(a, D_003FA298) || lib_atoi(a) > 0)
        fa = 1;
    out[0] = fb && fa ? '1' : '0';
    out[1] = 0;
    FUN_0033f7b0(&self->stack, out);
}
