#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char pad[140]; } Stream;

typedef struct {
    char pad000[8];
    /* 0x08 */ Stream stream;
    /* 0x94 */ char name[64];
    /* 0xD4 */ u8 fD4;
    char pad0D5[3];
    /* 0xD8 */ s32 fD8;
} Obj;

extern char D_003D2788[];

extern void lib_memset(void *, s32, s32);
extern void lib_strncpy(char *, const char *, s32);
extern s32 FUN_003230d0(Stream *, const char *);
extern void debug_print(s32, const char *, ...);
extern s32 FUN_00326920(Stream *);

void FUN_0019c7b8(Obj *self, const char *path, const char *name)
{
    lib_memset(&self->stream, 0, sizeof(self->stream));
    self->fD8 = 1;
    if (name) {
        lib_strncpy(self->name, name, 64);
        self->fD4 = 0;
    } else {
        self->name[0] = 0;
    }
    if (path) {
        s32 result = FUN_003230d0(&self->stream, path);
        debug_print(4, D_003D2788, result);
        if (!FUN_00326920(&self->stream)) {
            self->fD8 = 0;
        }
    }
}
