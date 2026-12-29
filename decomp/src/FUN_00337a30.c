#include "../include/function_names.h"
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

extern s32 lib_strcmp(const char *, const char *);
extern char *lib_strchr(char *, s32);
extern f64 lib_atof(const char *);
extern f32 lib_dptofp(f64);
extern s32 lib_atoi(const char *);
extern Obj331da0 *FUN_00331da0(void *, const char *, s32);
extern void FUN_00331f90(void *, const char *, s64);
extern void FUN_001a1278(void);
extern s32 FUN_0014fd40(void);
extern s32 menu_movie_is_playing(void);
extern void menu_movie_set_volume(f32);
extern void FUN_001ccd58(s32);
extern signed char player_pad_index(s32);
extern void FUN_001cccc8(s32);
extern void FUN_001cce40(void);
extern s64 actor_get_flags(void *);
extern void FUN_00166348(f32);

void flash_command_set(void *self, const char *name, char *arg, s32 value) {
    if (lib_strcmp(name, D_003EE588) == 0) {
        D_003F72C8 = value / 100.0f;
    } else if (lib_strcmp(name, D_003EE598) == 0) {
        D_003FA9A4 = value;
    } else if (lib_strcmp(name, D_003FA500) == 0) {
        D_003FA1A0 = value;
    } else if (lib_strcmp(name, D_003EE5A8) == 0) {
        D_003F860C = value / 100.0f;
    } else if (lib_strcmp(name, D_003EE5B8) == 0) {
        char *comma = lib_strchr(arg, ',');

        if (comma != 0) {
            char *s = comma + 1;
            f32 f;
            Obj331da0 *o;

            *comma = 0;
            while (*s == ' ') {
                s++;
            }
            f = lib_dptofp(lib_atof(s));
            o = FUN_00331da0(self, arg, 0);
            if (o != 0) {
                o->unk74 = f;
            }
        }
    } else if (lib_strcmp(name, D_003EE5C8) == 0) {
        D_003F7F80 = value / 100.0f;
        FUN_001a1278();
        if (FUN_0014fd40() != 0 && menu_movie_is_playing() != 0) {
            menu_movie_set_volume(D_003F7F80);
        }
    } else if (lib_strcmp(name, D_003EE5D8) == 0) {
        D_003F7DF8 = value;
    } else if (lib_strcmp(name, D_003FA410) == 0) {
        D_003FABF0 = value;
        if (value == 2) {
            FUN_001ccd58(0);
            FUN_001ccd58(1);
        } else {
            s32 r = player_pad_index(D_003FA174);

            if (D_003FA174 == 1) {
                FUN_001cccc8(r);
                if ((actor_get_flags(D_006C2D60[r ^ 1].unk6C) & 0x800000) != 0) {
                    FUN_001ccd58(r);
                    FUN_001cce40();
                }
                D_003FA174 = 0;
            } else {
                FUN_001cccc8(r ^ 1);
                if ((actor_get_flags(D_006C2D60[r].unk6C) & 0x800000) != 0) {
                    FUN_001ccd58(r ^ 1);
                    FUN_001cce40();
                }
            }
        }
    } else if (lib_strcmp(name, D_003EE5E8) == 0) {
        FUN_00166348(value / 100.0f);
    } else if (lib_strcmp(name, D_003EE5F8) == 0) {
        D_003FA9A8 = value;
    } else if (lib_strcmp(name, D_003EE608) == 0) {
        char *comma = lib_strchr(arg, ',');

        if (comma != 0) {
            char *s = comma + 1;

            *comma = 0;
            while (*s == ' ') {
                s++;
            }
            value = lib_atoi(s);
        }
        FUN_00331f90(self, arg, value);
    }
}
