#include "../include/function_names.h"
typedef int s32;

typedef struct { s32 a; s32 b; char name[0x10]; } Entry;

extern Entry D_00575AD8[][5];
extern s32 lib_strcasecmp(const char *a, const char *b);

s32 FUN_00168180(s32 *outA, s32 *outB, s32 row, s32 count, const char *name)
{
    s32 i;

    for (i = 0; i < count; i++) {
        Entry *e = &D_00575AD8[row][i];
        if (lib_strcasecmp(name, e->name) == 0) {
            *outA = e->a;
            *outB = e->b;
            return 1;
        }
    }
    return 0;
}
