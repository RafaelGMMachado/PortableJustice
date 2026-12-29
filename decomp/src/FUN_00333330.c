#include "../include/common.h"

typedef struct {
    char pad0[0xB8];
    char list[8];
} Obj;

extern char *FUN_0033f840(void *, char *);

char *FUN_00333330(Obj *self, char *buf) {
    return FUN_0033f840(self->list, buf);
}
