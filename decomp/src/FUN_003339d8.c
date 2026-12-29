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
extern const char D_003FA2A0[];

void FUN_003339d8(Movie *self)
{
    char buf[0x80];
    char out[0x10];
    char *s;

    s = FUN_0033f840(&self->stack, buf);
    if (s && lib_strcasecmp(s, D_003FA298)) {
        if (lib_strcasecmp(s, D_003FA2A0))
            out[0] = lib_atoi(s) == 0 ? '1' : '0';
        else
            out[0] = '1';
    } else {
        out[0] = '0';
    }
    out[1] = 0;
    FUN_0033f7b0(&self->stack, out);
}
