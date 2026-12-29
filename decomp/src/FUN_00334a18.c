#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct Action {
    /* 0x00 */ s32 type;
    char pad04[0x64];
    /* 0x68 */ void *code;
    /* 0x6C */ struct Action *next;
} Action;

typedef struct {
    /* 0x00 */ char *label;
    /* 0x04 */ Action *actions;
} Frame;

typedef struct {
    char pad00[0x50];
    /* 0x50 */ Frame *frames;
    char pad54[0x64];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern char *lib_strchr(const char *s, s32 c);
extern Movie *flash_find_movie(Movie *self, const char *path);
extern u16 FUN_00335370(Movie *self, const char *label);
extern s32 FUN_00334b58(Movie *self, void *code);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003EDCB0[];
extern const char D_003EDCE0[];

void FUN_00334a18(Movie *self)
{
    char buf[0x80];
    char *s, *p, *q;

    s = FUN_0033f840(&self->stack, buf);
    if (*s == ':') {
        s++;
    } else if (lib_strchr(s, '/')) {
        p = lib_strchr(s, ':');
        if (p) {
            *p = 0;
            self = flash_find_movie(self, (q = s, s = p + 1, q));
            asm("" : "=r"(p) : "0"(p));
            *p = ':';
        } else {
            self = flash_find_movie(self, s);
        }
    }
    if (self) {
        s32 f = FUN_00335370(self, s);

        if (f == 0xFFFF) {
            debug_print(0x40000, D_003EDCB0, s);
        } else {
            Action *a;

            for (a = self->frames[f].actions; a; a = a->next) {
                if (a->type == 4)
                    FUN_00334b58(self, a->code);
            }
        }
    } else {
        debug_print(0x40000, D_003EDCE0);
    }
}
