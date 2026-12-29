#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Level Level;

typedef struct Movie {
    char pad00[0x84];
    /* 0x84 */ struct Movie *parent;
    char pad88[4];
    /* 0x8C */ Level *level;
} Movie;

struct Level {
    char pad00[0xC];
    /* 0x0C */ Movie *movie;
};

extern u32 lib_strlen(const char *s);
extern s32 lib_strncmp(const char *a, const char *b, s32 n);
extern Level *FUN_0032f228(void *list, const char *name);
extern Movie *FUN_00331ad0(Movie *self, const char *name, s32 x);
extern void debug_print(s32 level, const char *fmt, ...);
extern void *D_003FA164;
extern const char D_003FA2C0[];
extern const char D_003EDC00[];
extern const char D_003EDC20[];
extern const char D_003EDC48[];
extern const char D_003EDC60[];

/* Resolve um caminho de alvo do Flash ("/a/b", "../x", "_level0/y"). */
Movie *flash_find_movie(Movie *self, char *path)
{
    char buf[0x10];
    char *p, *start;
    Movie *t;
    s32 n, len;
    char c;

    if (!path || !(len = lib_strlen(path)))
        return 0;
    if (*path == '/' && len == 1)
        return self->level->movie;
    p = path;
    n = 0;
    t = 0;
    if (*p == '_') {
        do {
            buf[n++] = *p++;
        } while (*p && *p != '/');
        buf[n] = 0;
        if (*p)
            p++;
        if (!lib_strncmp(buf, D_003FA2C0, 6)) {
            Level *lv = FUN_0032f228(D_003FA164, buf);

            if (*p == 0) {
                if (lv)
                    return lv->movie;
            } else if (lv) {
                t = lv->movie;
                goto walk;
            }
            debug_print(0x40000, D_003EDC00, buf);
            return 0;
        } else {
            t = FUN_00331ad0(self, buf, 0);
            goto end;
        }
    } else if (*p == '/') {
        t = self->level->movie;
        p = path + 1;
    } else if (p[0] == '.' && p[1] == '.' && p[2] == '/') {
        if (self->parent) {
            p += 3;
            if (!p || !*p)
                return self->parent;
            t = self->parent;
            while (p[0] == '.' && p[1] == '.' && p[2] == '/') {
                p += 3;
                t = t->parent;
            }
        } else {
            debug_print(0x40000, D_003EDC20);
            goto end;
        }
    } else {
        t = self;
    }
walk:
    start = p;
    goto test;
    do {
        if (c == '/') {
            *p = 0;
            if (t) {
                t = FUN_00331ad0(t, start, 0);
                start = p + 1;
                *p = c;
                if (!start || !*start)
                    goto end;
            } else {
                debug_print(0x40000, D_003EDC48);
                return 0;
            }
        }
        p++;
    test:
        c = *p;
    } while (c != 0);
    if (t && *start)
        t = FUN_00331ad0(t, start, 0);
end:
    if (!t)
        debug_print(0x40000, D_003EDC60, path);
    return t;
}
