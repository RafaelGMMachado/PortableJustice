#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Movie {
    char pad00[0xB8];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern s32 FUN_0033f7b0(Node **stack, char *s);
extern char *lib_strchr(const char *s, s32 c);
extern Movie *flash_find_movie(Movie *self, const char *path);
extern void flash_set_variable(Movie *self, const char *name, const char *value, s32 update);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003EDBA0[];

void FUN_00333ed8(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char *value, *name, *p;
    Movie *t;

    value = FUN_0033f840(&self->stack, b1);
    name = FUN_0033f840(&self->stack, b2);
    if (*name == ':')
        name++;
    p = lib_strchr(name, ':');
    if (p) {
        *p = 0;
        t = flash_find_movie(self, name);
        *p = ':';
        name = p + 1;
    } else {
        t = self;
    }
    if (t)
        flash_set_variable(t, name, value, 1);
    else
        debug_print(0x40000, D_003EDBA0, name);
}
