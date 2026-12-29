#include "../include/function_names.h"
#include "../include/common.h"

s32 lib_tolower(s32 c);

s32 lib_strcasecmp(const char *a, const char *b) {
    for (; *a != 0 && lib_tolower(*a) == lib_tolower(*b); a++, b++) {
    }
    return lib_tolower(*(const u8 *)a) - lib_tolower(*(const u8 *)b);
}
