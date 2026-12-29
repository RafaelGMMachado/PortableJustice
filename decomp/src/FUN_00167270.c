#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    f32 x, y, z;
    char pad[0x30];
    s32 idx;
} Point;

typedef struct {
    char *name;
    s32 count;
    s32 type;
    s32 flags;
    s32 f10;
    Point *points;
} Obj;

extern s32 lib_strstr(char *, char *);
extern char *lib_strchr(char *, s32);
extern s32 lib_strcasecmp(char *, char *);
extern s32 lib_sscanf(char *, char *, ...);
extern void *FUN_0017b478(s32, char *);
extern void FUN_001676d8(Obj *);

extern char D_003F7858[];
extern char D_003F7860[];
extern char D_003CE860[];
extern char D_003CE870[];
extern char D_003CE880[];
extern char D_003CE890[];
extern char D_003CE8A0[];
extern char D_003CE8B0[];
extern char D_003CE8C0[];

Obj *FUN_00167270(Obj *self, BYREF_PARAM(V3, pos), s32 a2, char **argv) { BYREF_LOCAL(V3, pos)
    s32 tmp;
    s32 i;
    s32 j;
    s32 rev;

    self->type = -1;
    self->name = 0;
    self->flags = 0;
    self->count = 0;
    self->points = 0;
    tmp = 0;
    for (i = 0; argv[i]; i++) {
        if (lib_strstr(argv[i], D_003F7858)) {
            self->name = lib_strchr(argv[i], '=') + 1;
            if (!lib_strcasecmp(self->name, D_003F7860))
                self->flags |= 1;
        } else if (lib_strstr(argv[i], D_003CE860)) {
            lib_sscanf(argv[i], D_003CE870, &self->type);
        } else if (lib_strstr(argv[i], D_003CE880)) {
            lib_sscanf(argv[i], D_003CE890, &tmp);
        } else if (lib_sscanf(argv[i], D_003CE8A0, &self->count)) {
            rev = 0;
            if (self->count < 0) {
                self->count = -self->count;
                rev = 1;
            }
            self->points = FUN_0017b478(self->count << 6, D_003CE8B0);
            i++;
            if (!rev) {
                for (j = 0; j < self->count; j++, i++) {
                    lib_sscanf(argv[i], D_003CE8C0, &self->points[j].x, &self->points[j].y, &self->points[j].z);
                    self->points[j].idx = j;
                }
            } else {
                s32 k;

                for (k = 0; k < self->count; k++) {
                    lib_sscanf(argv[i + self->count - k - 1], D_003CE8C0, &self->points[k].x,
                                 &self->points[k].y, &self->points[k].z);
                    self->points[k].idx = k;
                }
                i += self->count;
            }
            i--;
        }
    }
    FUN_001676d8(self);
    return self;
}
