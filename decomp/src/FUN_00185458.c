#include "../include/function_names.h"
typedef int s32; typedef float f32; typedef double f64;

extern char D_003F5A81[];
extern s32 lib_strlen(char *);
extern s32 lib_strncmp(char *, char *, s32);
extern f64 lib_atof(char *);
extern f32 lib_dptofp(f64);

f32 FUN_00185458(char **env, char *name, s32 idx)
{
    char buf[128];
    s32 i;
    s32 len;
    char *p;

    if (env != 0) {
        if (*env == 0) return 0.0f;
        p = name;
        i = 0;
        while (*p != 0) {
            char c = *(unsigned char *)p;
            s32 t = c + 32;
            if ((D_003F5A81[c] & 1) == 0) t = c;
            buf[i] = t;
            p++;
            i++;
        }
        buf[i] = 0;
        len = lib_strlen(buf);
        if (*env != 0) {
            do {
                if (lib_strncmp(*env, buf, len) == 0 && (*env)[len] == 61) {
                    if (--idx == -1) return lib_dptofp(lib_atof(*env + len + 1));
                }
                env++;
            } while (*env != 0);
        }
    }
    return 0.0f;
}
