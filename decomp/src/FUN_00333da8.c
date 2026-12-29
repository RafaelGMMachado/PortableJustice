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
extern Movie *flash_find_movie(Movie *self, const char *path);
extern void flash_set_property(Movie *clip, s32 prop, const char *value);

void FUN_00333da8(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char b3[0x80];
    char *value, *index;
    Movie *t;
    s32 prop;

    value = FUN_0033f840(&self->stack, b1);
    index = FUN_0033f840(&self->stack, b2);
    t = flash_find_movie(self, FUN_0033f840(&self->stack, b3));
    prop = lib_atoi(index);
    if (t)
        flash_set_property(t, prop, value);
    else
        flash_set_property(self, prop, value);
}
