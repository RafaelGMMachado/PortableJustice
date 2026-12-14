#include "../include/common.h"

typedef struct Player6c2d60 {
    char pad0[0x6C];
    void *unk6C;
    char pad70[0x48];
} Player6c2d60;

typedef struct Obj331da0 {
    char pad0[0x74];
    f32 unk74;
} Obj331da0;

extern const char D_003EE588[];
extern const char D_003EE598[];
extern const char D_003EE5A8[];
extern const char D_003EE5B8[];
extern const char D_003EE5C8[];
extern const char D_003EE5D8[];
extern const char D_003EE5E8[];
extern const char D_003EE5F8[];
extern const char D_003EE608[];
extern const char D_003FA410[];
extern const char D_003FA500[];
extern f32 D_003F72C8;
extern s32 D_003FA9A4;
extern s8 D_003FA1A0;
extern f32 D_003F860C;
extern f32 D_003F7F80;
extern s32 D_003F7DF8;
extern s32 D_003FABF0;
extern s32 D_003FA174;
extern s32 D_003FA9A8;
extern Player6c2d60 D_006C2D60[];

extern s32 FUN_00374f74(const char *, const char *);
extern char *FUN_00374dd4(char *, s32);
extern f64 FUN_00376c80(const char *);
extern f32 FUN_00345798(f64);
extern s32 FUN_00376cc0(const char *);
extern Obj331da0 *FUN_00331da0(void *, const char *, s32);
extern void FUN_00331f90(void *, const char *, s32);
extern void FUN_001a1278(void);
extern s32 FUN_0014fd40(void);
extern s32 FUN_0031c578(void);
extern void FUN_0031c5f8(f32);
extern void FUN_001ccd58(s32);
extern s32 FUN_001cce68(s32);
extern void FUN_001cccc8(s32);
extern void FUN_001cce40(void);
extern s64 FUN_00188fc8(void *);
extern void FUN_00166348(f32);

void FUN_00337a30(void *self, const char *name, char *arg, s32 value) {
    if (FUN_00374f74(name, D_003EE588) == 0) {
        D_003F72C8 = value / 100.0f;
    } else if (FUN_00374f74(name, D_003EE598) == 0) {
        D_003FA9A4 = value;
    } else if (FUN_00374f74(name, D_003FA500) == 0) {
        D_003FA1A0 = value;
    } else if (FUN_00374f74(name, D_003EE5A8) == 0) {
        D_003F860C = value / 100.0f;
    } else if (FUN_00374f74(name, D_003EE5B8) == 0) {
        char *comma = FUN_00374dd4(arg, ',');

        if (comma != 0) {
            char *s = comma + 1;
            f32 f;
            Obj331da0 *o;

            *comma = 0;
            while (*s == ' ') {
                s++;
            }
            f = FUN_00345798(FUN_00376c80(s));
            o = FUN_00331da0(self, arg, 0);
            if (o != 0) {
                o->unk74 = f;
            }
        }
    } else if (FUN_00374f74(name, D_003EE5C8) == 0) {
        D_003F7F80 = value / 100.0f;
        FUN_001a1278();
        if (FUN_0014fd40() != 0 && FUN_0031c578() != 0) {
            FUN_0031c5f8(D_003F7F80);
        }
    } else if (FUN_00374f74(name, D_003EE5D8) == 0) {
        D_003F7DF8 = value;
    } else if (FUN_00374f74(name, D_003FA410) == 0) {
        D_003FABF0 = value;
        if (value == 2) {
            FUN_001ccd58(0);
            FUN_001ccd58(1);
        } else {
            s32 r = FUN_001cce68(D_003FA174);

            if (D_003FA174 == 1) {
                FUN_001cccc8(r);
                if ((FUN_00188fc8(D_006C2D60[r ^ 1].unk6C) & 0x800000) != 0) {
                    FUN_001ccd58(r);
                    FUN_001cce40();
                }
                D_003FA174 = 0;
            } else {
                FUN_001cccc8(r ^ 1);
                if ((FUN_00188fc8(D_006C2D60[r].unk6C) & 0x800000) != 0) {
                    FUN_001ccd58(r ^ 1);
                    FUN_001cce40();
                }
            }
        }
    } else if (FUN_00374f74(name, D_003EE5E8) == 0) {
        FUN_00166348(value / 100.0f);
    } else if (FUN_00374f74(name, D_003EE5F8) == 0) {
        D_003FA9A8 = value;
    } else if (FUN_00374f74(name, D_003EE608) == 0) {
        char *comma = FUN_00374dd4(arg, ',');

        if (comma != 0) {
            char *s = comma + 1;

            *comma = 0;
            while (*s == ' ') {
                s++;
            }
            value = FUN_00376cc0(s);
        }
        FUN_00331f90(self, arg, value);
    }
}
