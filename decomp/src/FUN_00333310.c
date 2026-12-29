#include "../include/common.h"

typedef struct {
    char pad0[0xB8];
    char list[8];
} Obj;

extern void FUN_0033f7b0(void *, const char *);

void FUN_00333310(Obj *self, const char *s) {
    FUN_0033f7b0(self->list, s);
}
