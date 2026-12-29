/* FUN_00193cf8: construtor do gerenciador: 15 entradas de 0xDC bytes e um subobjeto. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char data[0xDC];
} Entry;

typedef struct Sub Sub;

typedef struct {
    Entry *entries;
    Sub *sub;
    s32 f8;
    s32 fC;
} Mgr;

extern char D_003D1F80[];
extern char D_003D1FD8[];
extern void *FUN_0017b478(s32 size, const char *tag);
extern void FUN_001937d8(Entry *e);
extern Sub *FUN_00196140(void *mem);
extern void FUN_001961a0(Sub *sub);
extern void pathfinding_shutdown(void);

void FUN_00193cf8(Mgr *self)
{
    s32 i;

    self->entries = FUN_0017b478(15 * sizeof(Entry), D_003D1FD8);
    for (i = 0; i < 15; i++) {
        FUN_001937d8(&self->entries[i]);
    }
    self->sub = FUN_00196140(FUN_0017b478(0xFC, D_003D1F80));
    FUN_001961a0(self->sub);
    self->f8 = 0;
    self->fC = 0;
    pathfinding_shutdown();
}
