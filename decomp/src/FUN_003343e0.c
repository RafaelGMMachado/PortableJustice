#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern s32 lib_atoi(const char *s);
extern void lib_strcpy(char *dst, const char *src);
extern void lib_strncpy(char *dst, const char *src, s32 n);

void FUN_003343e0(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char b3[0x80];
    char out[0x80];
    s32 n, i;
    char *s;

    n = lib_atoi(FUN_0033f840(&self->stack, b1));
    i = lib_atoi(FUN_0033f840(&self->stack, b2));
    s = FUN_0033f840(&self->stack, b3);
    if (i <= 0)
        i = 1;
    if (n == -1) {
        lib_strcpy(out, s + (i - 1));
    } else {
        lib_strncpy(out, s + (i - 1), n);
        out[n] = 0;
    }
    FUN_0033f7b0(&self->stack, out);
}
