#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xB8];
    char list[8];
} Obj334858;

extern char *FUN_0033f840(void *, char *);
extern void *flash_find_movie(Obj334858 *, char *);

void *FUN_00334858(Obj334858 *self) {
    char buf[128];

    return flash_find_movie(self, FUN_0033f840(self->list, buf));
}
