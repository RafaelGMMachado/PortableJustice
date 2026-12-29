#include "../include/function_names.h"
typedef int s32;
extern const char *D_003A67E8[];
extern char D_006D5650[];
char *lib_strchr(char *, int);
s32 lib_strcmp(const char *, const char *);
char *lib_strcpy(char *, const char *);
s32 lib_atoi(const char *);
void FUN_001ad0d0(s32, s32);

void FUN_001acfa0(const char *src)
{
    char *line;
    char *end;
    char *val;
    s32 i;

    if (src != 0) {
        { char *b = D_006D5650; lib_strcpy(b, src); line = b; }
        do {
            end = lib_strchr(line, ',');
            if (end != 0)
                *end = 0;
            val = lib_strchr(line, ':');
            if (val != 0)
                *val = 0;
            val++;
            while (*val == ' ')
                val++;
            for (i = 0; i < 15; i++) {
                if (!lib_strcmp(line, D_003A67E8[i])) {
                    FUN_001ad0d0(i, lib_atoi(val));
                    break;
                }
            }
            if (end == 0)
                break;
            line = end + 1;
            while (*line == ' ')
                line++;
        } while (1);
    }
}
