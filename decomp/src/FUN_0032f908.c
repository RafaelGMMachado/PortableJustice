#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FA158, 4");
asm(".extern D_003FA15C, 4");
asm(".extern D_003FA160, 4");
asm(".extern D_003FA178, 4");
asm(".extern D_003FA190, 8");
asm(".extern D_003FA1A4, 4");
asm(".extern D_003FA1A8, 4");

extern void *D_003FA158;
extern void *D_003FA15C;
extern void *D_003FA160;
extern s32 D_003FA178;
extern const char *D_003FA190[2];
extern s32 D_003FA1A4;
extern s32 D_003FA1A8;
extern char D_003ED598[];
extern char D_003ED5B8[];
extern char D_003ED5C8[];
extern char D_003ED5D8[];
extern char D_003ED5E8[];
extern char D_003ED638[];
extern char D_003FA200[];

extern s32 lib_strcasecmp(const char *, const char *);
extern s32 FUN_0017b418(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_001651b0(s32);
extern void debug_print(s32, const char *, ...);
extern s32 lib_operator_new(void *, const char *, void *, const char *);
extern void FUN_0019bf68(s32);

void FUN_0032f908(const char *name, void *data) {
    if (D_003FA158 != 0 && D_003FA15C != 0) {
        D_003FA1A4 = 0;
        if (lib_strcasecmp(name, D_003ED5B8) == 0) {
            lib_operator_new(D_003FA15C, name, data, D_003FA200);
        } else if (lib_strcasecmp(name, D_003ED5C8) == 0 || lib_strcasecmp(name, D_003ED5D8) == 0) {
            debug_print(0x40000, D_003ED5E8, FUN_0017b418() >> 10, FUN_0017b4e0() >> 10, FUN_001651b0(0));
            lib_operator_new(D_003FA160, name, data, D_003FA200);
        } else if (lib_strcasecmp(name, D_003ED598) == 0) {
            lib_operator_new(D_003FA158, name, data, D_003FA200);
        } else if (lib_strcasecmp(name, D_003ED638) == 0) {
            if (D_003FA1A8 != 0) {
                FUN_0019bf68(1);
            }
            lib_operator_new(D_003FA15C, name, data, D_003FA190[D_003FA178]);
            D_003FA178 ^= 1;
            if (D_003FA1A8 != 0) {
                FUN_0019bf68(0);
            }
        }
    }
}
