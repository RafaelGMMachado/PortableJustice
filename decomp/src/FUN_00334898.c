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
extern s32 lib_strcasecmp(const char *a, const char *b);
extern s32 lib_strncmp(const char *a, const char *b, s32 n);
extern Movie *flash_find_movie(Movie *self, const char *path);
extern s32 lib_operator_new(void *list, const char *name, void *data, const char *group);
extern void FUN_0032f128(void *list, const char *name);
extern void FUN_00340108(Movie *self, const char *kind, const char *url, s32 flag);
extern void debug_print(s32 level, const char *fmt, ...);
asm(".extern D_003FA164, 4");
extern void *D_003FA164;
extern const char D_003FA2C0[];
extern const char D_003FA2C8[];
extern const char D_003FA2D0[];
extern const char D_003FA2D8[];
extern const char D_003EDC88[];
extern const char D_003EDCA0[];

void FUN_00334898(Movie *self)
{
    char b1[0x80];
    char b2[0x80];
    char *target, *url;
    s32 n;

    target = FUN_0033f840(&self->stack, b1);
    url = FUN_0033f840(&self->stack, b2);
    if (!url || !*url) {
        FUN_0032f128(D_003FA164, target);
        return;
    }
    n = lib_strlen(url);
    if (!lib_strcasecmp(url + (n - 3), D_003FA2C8)) {
        if (!lib_strncmp(target, D_003FA2C0, 6)) {
            lib_operator_new(D_003FA164, url, 0, target);
        } else if (target && *target) {
            debug_print(0x40000, D_003EDC88, url, target);
            flash_find_movie(self, target);
        }
    } else {
        if (target && *target)
            self = flash_find_movie(self, target);
        if (!lib_strcasecmp(url + (n - 3), D_003FA2D0))
            FUN_00340108(self, D_003EDCA0, url, 1);
        else
            FUN_00340108(self, D_003FA2D8, url, 0);
    }
}
