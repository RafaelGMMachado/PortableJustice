#include "../include/function_names.h"
typedef int s32;
extern const char *D_003A9F60[];
extern s32 lib_strcasecmp(const char *, const char *);

s32 FUN_00320c98(const char *name)
{
    s32 i;

    if (name) {
        for (i = 0; D_003A9F60[i]; i++) {
            if (lib_strcasecmp(name, D_003A9F60[i]) == 0)
                return 1;
        }
    }
    return 0;
}
