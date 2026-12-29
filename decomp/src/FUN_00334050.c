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
extern void lib_strcpy(char *dst, const char *src);
extern void lib_strcat(char *dst, const char *src);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003EDBC8[];

void FUN_00334050(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char out[0x80];
    char *a, *b;

    b = FUN_0033f840(&self->stack, b1);
    a = FUN_0033f840(&self->stack, b2);
    lib_strcpy(out, a);
    if (lib_strlen(out) + lib_strlen(b) < 0x80) {
        lib_strcat(out, b);
        FUN_0033f7b0(&self->stack, out);
    } else {
        debug_print(0x40000, D_003EDBC8, out, b);
    }
}
