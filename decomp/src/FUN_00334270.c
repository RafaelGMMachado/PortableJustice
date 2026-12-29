#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xB8];
    char list[8];
} Obj334270;

extern u32 FUN_0031c6a0(void);
extern s32 lib_sprintf(char *, const char *, ...); /* sprintf */
extern void FUN_0033f7b0(void *, const char *);
extern const char D_003FA258[];

void FUN_00334270(Obj334270 *self) {
    char buf[128];
    const char *fmt = D_003FA258;

    lib_sprintf(buf, fmt, FUN_0031c6a0());
    FUN_0033f7b0(self->list, buf);
}
