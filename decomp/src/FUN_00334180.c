#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern s32 lib_strcmp(const char *a, const char *b);

void FUN_00334180(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x10];
    char *a, *b;

    a = FUN_0033f840(&self->stack, b1);
    b = FUN_0033f840(&self->stack, b2);
    out[0] = lib_strcmp(b, a) < 0 ? '1' : '0';
    out[1] = 0;
    FUN_0033f7b0(&self->stack, out);
}
