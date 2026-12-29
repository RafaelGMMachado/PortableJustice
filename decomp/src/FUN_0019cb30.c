/* Executa um public do script do objeto (mesma classe da FUN_0019cc70). */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct FUN_0019cb30_Self;

struct FUN_0019cb30_VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)();
};

struct FUN_0019cb30_VTable {
    u8 pad00[0x28];
    struct FUN_0019cb30_VEntry run;    /* 0x28 */
    u8 pad30[0x08];
    struct FUN_0019cb30_VEntry ready;  /* 0x38 */
};

struct FUN_0019cb30_Self {
    struct FUN_0019cb30_VTable *vtbl; /* 0x00 */
    u8 pad04[4];
    u8 amx[0xF8];                     /* 0x08 */
    s32 busy;                         /* 0x100 */
};

extern void debug_print(s32 type, const char *message, ...);
extern s32 FUN_00323598(void *amx, const char *name, s32 *index);
extern s32 FUN_0019c6d8(void);
extern void FUN_0019cd88(struct FUN_0019cb30_Self *self);

extern const char D_003D2848[];
extern const char D_003D2898[];
extern const char D_003D28D8[];

s32 ScriptFile_v4(struct FUN_0019cb30_Self *self, const char *name)
{
    s32 index;
    s32 ret;
    s32 err;

    if (self->busy != 0) {
        debug_print(4, D_003D2848);
        return 0;
    }

    ret = 0;
    if (name != 0 && self->vtbl->ready.fn((u8 *)self + self->vtbl->ready.delta) != 0) {
        err = FUN_00323598(self->amx, name, &index);
        if (err != 0) {
            if (FUN_0019c6d8() != 0)
                debug_print(4, D_003D2898, name, err);
            FUN_0019cd88(self);
        } else {
            ret = self->vtbl->run.fn((u8 *)self + self->vtbl->run.delta, index);
        }
    } else {
        FUN_0019cd88(self);
        if (FUN_0019c6d8() != 0) {
            if (name != 0 && self->vtbl->ready.fn((u8 *)self + self->vtbl->ready.delta) == 0)
                debug_print(4, D_003D28D8, name);
        }
    }
    return ret;
}
