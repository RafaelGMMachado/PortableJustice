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
extern char *lib_strchr(const char *s, s32 c);
extern Movie *flash_find_movie(Movie *self, const char *path);
extern char *flash_get_variable(Movie *self, const char *name);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003FA288[];
extern const char D_003EDB78[];

void FUN_00333350(Movie *self)
{
    char buf[0x80];
    Movie *t;
    char *s, *p;

    t = self;
    s = FUN_0033f840(&self->stack, buf);
    if (!lib_strcasecmp(s, D_003FA288)) {
        char out[0x10];

        out[0] = 0;
        out[1] = 0;
        FUN_0033f7b0(&self->stack, out);
        return;
    }
    p = lib_strchr(s, ':');
    if (p) {
        *p = 0;
        t = flash_find_movie(self, s);
        s = p + 1;
        *p = ':';
    }
    if (t)
        FUN_0033f7b0(&self->stack, flash_get_variable(t, s));
    else
        debug_print(0x40000, D_003EDB78);
}
