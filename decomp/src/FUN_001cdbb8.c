/* FUN_001cdbb8: le ate 8 numeros separados por virgula de "?a,b,..." em out[] e devolve quantos leu. */
#include "../include/function_names.h"
#include "../include/common.h"

extern char *lib_strcpy(char *, const char *);
extern char *lib_strchr(char *, s32);
extern s32 lib_atoi(const char *);

s8 FUN_001cdbb8(s16 *out, const char *text)
{
    char buf[0x80];
    char *s;
    char *comma;
    s8 n = 0;
    s32 i;

    lib_strcpy(buf, text);
    s = buf + 1;
    for (i = 0; i < 8; i++) {
        comma = lib_strchr(s, ',');
        if (comma)
            *comma = 0;
        if (*s == 'f' || *s == ' ')
            s++;
        out[i] = (f32)lib_atoi(s);
        n++;
        if (!comma)
            break;
        s = comma + 1;
    }
    return n;
}
