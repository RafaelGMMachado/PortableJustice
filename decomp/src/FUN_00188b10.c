typedef struct W { char pad[0x30]; char **env; } W;
extern char D_003F5A81[];
extern int FUN_00376cc0(char *);
extern int FUN_003751d8(char *);
extern int FUN_003754d8(char *, char *, int);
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
        len = FUN_003751d8(buf);
        if (*o->env != 0) {
            off = 0;
            do {
                if (FUN_003754d8(ENV(o, off), buf, len) == 0 && ENV(o, off)[len] == 61) {
                    idx--;
                    if (idx == -1) return FUN_00376cc0(ENV(o, off) + len + 1);
                }
                off++;
            } while (ENV(o, off) != 0);
        }
    }
    return 0;
}
