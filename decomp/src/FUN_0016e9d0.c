#include "../include/function_names.h"
extern char D_003B6348[];
extern void HUDMessage_construct(char *);

char *HUDTipMessage_construct(char *self)
{
    HUDMessage_construct(self);
    *(char **)(self + 0x64C) = D_003B6348;
    *(int *)(self + 0x534) = 2;
    *(int *)(self + 0x6AC) = 0;
    *(int *)(self + 0x7C4) = 0;
    self[0x6B0] = 0;
    *(int *)(self + 0x7C0) = 0;
    *(int *)(self + 0x7B4) = 0;
    *(int *)(self + 0x7B8) = 0;
    *(int *)(self + 0x7BC) = 0;
    return self;
}
