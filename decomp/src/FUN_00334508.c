#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern u32 lib_strlen(const char *s);
extern s32 lib_sprintf(char *out, const char *fmt, ...);
extern const char D_003FA258[];

void FUN_00334508(Movie *self)
{
    char buf[0x80];
    char out[0x10];
    char *s;

    s = FUN_0033f840(&self->stack, buf);
    lib_sprintf(out, D_003FA258, lib_strlen(s) < 2 ? *s : 0);
    FUN_0033f7b0(&self->stack, out);
}
