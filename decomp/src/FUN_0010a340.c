#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    V3 pos;
    s16 a;
    s16 b;
    s16 c;
    s8 f12;
    s8 f13;
    s8 f14;
    s8 f15;
    char name[0x10];
} Entry;

typedef struct {
    u8 pad0[0x190];
    Entry e[75];
    s8 count;
} Obj;

extern char *lib_strncpy(char *dst, const char *src, u32 n);
extern s16 FUN_00185330(void *o, const char *key, s32 def);
extern char D_003C9A20[];
extern char D_003C9A30[];

void FUN_0010a340(Obj *self, const char *name, BYREF_PARAM(V3, pos), s16 c, void *res)
{ BYREF_LOCAL(V3, pos)
    self->e[self->count].f15 = 1;
    self->e[self->count].f12 = 0;
    self->e[self->count].f13 = 0;
    self->e[self->count].f14 = 0;
    lib_strncpy(self->e[self->count].name, name, 0x10);
    self->e[self->count].c = c;
    self->e[self->count].pos = pos;
    self->e[self->count].a = FUN_00185330(res, D_003C9A20, 0);
    self->e[self->count].b = FUN_00185330(res, D_003C9A30, 0);
    if (self->e[self->count].a == 0) {
        self->e[self->count].a = 0x2328;
    }
    if (self->e[self->count].b == 0) {
        self->e[self->count].b = 0x3A98;
    }
    self->count++;
}
