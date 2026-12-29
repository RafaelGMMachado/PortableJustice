#include "../include/function_names.h"
extern char D_003B6278[];
extern void DArray_HUDMessageManager_msgItem_construct(char *, int);

char *HUDMessageManager_construct(char *self)
{
    *(char **)(self + 0x24) = D_003B6278;
    DArray_HUDMessageManager_msgItem_construct(self, 0x19);
    *(int *)(self + 0x14) = 1;
    *(int *)(self + 0x1C) = 0;
    *(int *)(self + 0x20) = 0;
    return self;
}
