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
extern s32 lib_sprintf(char *out, const char *fmt, ...);
extern const char D_003FA258[];
extern u32 D_003F7278;

static inline s32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_003342c0(Movie *self)
{
    char buf[0x80];
    char out[0x20];

    lib_sprintf(out, D_003FA258, rnd() % lib_atoi(FUN_0033f840(&self->stack, buf)));
    FUN_0033f7b0(&self->stack, out);
}
