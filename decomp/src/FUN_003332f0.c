#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x80];
    char list[8];
} Obj;

extern void *FUN_00340050(void *, const char *);

void *flash_get_variable(Obj *self, const char *name) {
    return FUN_00340050(self->list, name);
}
