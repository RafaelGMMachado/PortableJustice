/* Init, then registers FUN_0014be00 with a name table. */
#include "../include/function_names.h"
extern void floor_sprites_init(void);
extern void task_drawFloorSprites(void);
extern char D_003CBBF8[];
extern void task_add(void (*)(void), int, char *, int);

void FUN_0014b6a8(void)
{
    floor_sprites_init();
    task_add(task_drawFloorSprites, 0x1C, D_003CBBF8, 1);
}
