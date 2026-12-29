#include "../include/function_names.h"
extern char D_003B6580[];
extern void list_free_all(char *);
extern void HUDMessage_destroy(char *, int);

void HUDCounterMessage_destroy(char *self, int flags)
{
    *(char **)(self + 0x64C) = D_003B6580;
    list_free_all(self + 0x7AC);
    HUDMessage_destroy(self, flags);
}
