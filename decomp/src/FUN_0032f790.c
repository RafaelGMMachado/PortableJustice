#include "../include/common.h"

typedef struct { u8 pad00[0x0C]; void *root; } Movie;
typedef struct { Movie *movie; } Player;

extern s32 D_003FA19C;
extern char D_003ED528[];
asm(".extern D_003FA19C, 4");

extern void FUN_00332118(void *, char *);

void FUN_0032f790(Player **self)
{
    D_003FA19C = 1;
    FUN_00332118((*self)->movie->root, D_003ED528);
}
