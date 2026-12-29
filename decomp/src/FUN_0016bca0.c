/* Copies a 256-byte name and terminates it. */
#include "../include/function_names.h"
extern void lib_strncpy(char *, const char *, int);

void HUDMessage_v13(char *o, const char *s)
{
    lib_strncpy(o + 0x538, s, 0x100);
    o[0x638] = 0;
}
