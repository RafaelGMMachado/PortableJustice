#include "../include/function_names.h"
struct V2 { float x, y; };
extern void FUN_002b6ab8(struct V2 *, char *);

int StandardSteering_v3(char *o)
{
    struct V2 f;
    FUN_002b6ab8(&f, o);
    return f.x != -1.0f;
}
