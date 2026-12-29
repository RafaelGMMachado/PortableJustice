/* amx_FindPubVar (Small/Pawn, amx.c): busca binaria pelo nome. */
#include "../include/function_names.h"
typedef int s32;

typedef struct Amx Amx;

extern s32 FUN_00323678(Amx *amx, s32 *number);
extern s32 FUN_003236e0(Amx *amx, s32 index, char *varname, s32 *amx_addr);
extern s32 lib_strcmp(const char *, const char *);

s32 FUN_003237b0(Amx *amx, const char *varname, s32 *amx_addr)
{
    s32 first, last, mid, result;
    char pname[32];
    s32 paddr;

    FUN_00323678(amx, &last);
    last--;
    first = 0;
    while (first <= last) {
        mid = (first + last) / 2;
        FUN_003236e0(amx, mid, pname, &paddr);
        result = lib_strcmp(pname, varname);
        if (result > 0) {
            last = mid - 1;
        } else if (result < 0) {
            first = mid + 1;
        } else {
            *amx_addr = paddr;
            return 0;
        }
    }
    *amx_addr = 0;
    return 19;
}
