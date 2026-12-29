#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xB8];
    char list[8];
} Obj3344A8;

extern char *FUN_0033f840(void *, char *);
extern s32 lib_atoi(const char *); /* atoi */
extern s32 lib_sprintf(char *, const char *, ...); /* sprintf */
extern void FUN_0033f7b0(void *, const char *);
extern const char D_003FA2B8[];

void FUN_003344a8(Obj3344A8 *self) {
    char buf[128];
    char num[16];
    s32 n = lib_atoi(FUN_0033f840(self->list, buf));

    lib_sprintf(num, D_003FA2B8, n);
    FUN_0033f7b0(self->list, num);
}
