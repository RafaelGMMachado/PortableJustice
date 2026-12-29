#include "../include/function_names.h"
extern char D_003F5A81[];
extern int lib_strlen(char *);
extern int lib_strncmp(char *, char *, int);

char *FUN_00185588(char **env, char *name, int idx)
{
    char buf[128];
    int i;
    int len;
    char *p;
    if (env != 0) {
        if (*env == 0) return 0;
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
        if (*env != 0) do {
            if (lib_strncmp(*env, buf, len) == 0 && (*env)[len] == 61) {
                idx--;
                if (idx == -1) return *env + len + 1;
            }
            env++;
        } while (*env != 0);
    }
    return 0;
}
