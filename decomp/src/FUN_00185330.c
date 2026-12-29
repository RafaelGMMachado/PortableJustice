/* FUN_00185330: getenv do n-esimo "nome=valor" (nome em minusculas), devolvendo o valor como inteiro. */
#include "../include/function_names.h"
extern const char D_003F5A81[];
extern int lib_strlen(const char *);
extern int lib_strncmp(const char *, const char *, unsigned int);
extern int lib_atoi(const char *);

static inline int lower(char c)
{
    return (D_003F5A81[c] & 1) ? c + 32 : c;
}

int FUN_00185330(char **env, const char *name, int n)
{
    char buf[128];
    int i;
    int len;

    if (!env || !*env)
        return 0;
    {
        const char *p = name;
        for (i = 0; *p; i++)
            buf[i] = lower(*p++);
    }
    buf[i] = 0;
    len = lib_strlen(buf);
    while (*env) {
        if (!lib_strncmp(*env, buf, len)) {
            char *e = *env + len;
            if (*e == '=' && --n == -1)
                return lib_atoi(e + 1);
        }
        env++;
    }
    return 0;
}
