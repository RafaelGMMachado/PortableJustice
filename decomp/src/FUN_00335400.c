/* FUN_00335400: separa uma lista de inteiros por virgulas em out[0..n-1]; a string e restaurada no fim. */
#include "../include/function_names.h"
#include "../include/common.h"

extern char *lib_strchr(char *s, s32 c);
extern s32 lib_atoi(const char *s);

void FUN_00335400(void *self, s32 *out, s32 n, char *s)
{
    s32 i;

    for (i = 0; i < n; i++) {
        char *end;

        while (*s == ' ') {
            s++;
        }
        end = lib_strchr(s, ',');
        if (end) {
            *end = 0;
        }
        out[i] = lib_atoi(s);
        if (end) {
            *end = ',';
            s = end + 1;
        }
    }
}
