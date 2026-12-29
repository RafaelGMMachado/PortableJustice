/* amx_FindPublic (Small/Pawn, amx.c): busca binária pelo nome. */
#include "../include/function_names.h"
typedef int s32;

extern s32 FUN_00323480(void *amx, s32 *number);             /* amx_NumPublics */
extern s32 FUN_003234e8(void *amx, s32 index, char *name);   /* amx_GetPublic */
extern s32 lib_strcmp(const char *a, const char *b);       /* strcmp */

#define AMX_ERR_NONE 0
#define AMX_ERR_NOTFOUND 19
#define INT_MAX 0x7FFFFFFF

s32 FUN_00323598(void *amx, const char *name, s32 *index)
{
    s32 first, last, mid, result;
    char pname[32];

    FUN_00323480(amx, &last);
    last--;
    first = 0;
    while (first <= last) {
        mid = (first + last) / 2;
        FUN_003234e8(amx, mid, pname);
        result = lib_strcmp(pname, name);
        if (result > 0) {
            last = mid - 1;
        } else if (result < 0) {
            first = mid + 1;
        } else {
            *index = mid;
            return AMX_ERR_NONE;
        }
    }
    *index = INT_MAX;
    return AMX_ERR_NOTFOUND;
}
