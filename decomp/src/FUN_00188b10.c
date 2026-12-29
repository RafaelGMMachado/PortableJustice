#include "../include/function_names.h"
typedef struct W { char pad[0x30]; char **env; } W;
extern char D_003F5A81[];
extern int lib_atoi(char *);
extern int lib_strlen(char *);
extern int lib_strncmp(char *, char *, int);
#define ENV(o, off) ((o)->env[off])

int FUN_00188b10(W *o, char *name, int idx)
{
    char buf[128];
    int i;
    int len;
    int off;
    char *p;
    if (o->env != 0) {
        if (*o->env == 0) return 0;
        p = name;
        i = 0;
        while (*p != 0) {
            char c = *(unsigned char *)p;
            int t = c + 32;
            if ((D_003F5A81[c] & 1) == 0) t = c;
            buf[i] = t;
            p++;
            i++;
        }
        buf[i] = 0;
        len = lib_strlen(buf);
        if (*o->env != 0) {
            off = 0;
            do {
                if (lib_strncmp(ENV(o, off), buf, len) == 0 && ENV(o, off)[len] == 61) {
                    idx--;
                    if (idx == -1) return lib_atoi(ENV(o, off) + len + 1);
                }
                off++;
            } while (ENV(o, off) != 0);
        }
    }
    return 0;
}
