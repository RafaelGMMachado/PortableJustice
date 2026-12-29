/* Reads a flag of the object returned by FUN_0025a298 for the member at +4. */
#include "../include/function_names.h"
struct Info { char pad[0x4b0]; int f; };
extern struct Info *handle_target(void *);

int FUN_0013bfb0(char *o)
{
    return handle_target(o + 4)->f;
}
