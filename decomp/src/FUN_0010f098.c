/* Carrega as 13 entradas do menu (recursos) e inicializa a camera (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3__FUN_0010f098 {
    f32 x;
    f32 y;
    f32 z;
} V3__FUN_0010f098;

typedef struct Mtx__FUN_0010f098 {
    f32 m[12];
} Mtx__FUN_0010f098;

typedef struct Ent__FUN_0010f098 {
    u8 flag;
    char pad1[0x77];
} Ent__FUN_0010f098;

extern Ent__FUN_0010f098 D_003A5CE0[];
extern char D_003A51E8[];
extern char D_003C9AE8[];
extern char D_003C9AF8[];
extern void *D_004BFF80[];
extern s32 D_003FA934;
extern s32 D_003FA938;
extern s32 D_003FA93C;
extern s32 D_003FA948;
extern s32 D_003FABF0;
extern s32 D_003F6EC4;
extern s32 D_003F8058;

void FUN_001c0380(s32);
s32 FUN_001105c0(s32);
s32 lib_atoi(char *);
void *lump_get(void *);
void *FUN_001bf978(s32, s32, s32, s32);
void lib_memset(void *, s32, s32);
void FUN_00140fb0(Mtx__FUN_0010f098 *);
void FUN_00141bf0(Mtx__FUN_0010f098 *, s32, s32);
void world_set_view(V3__FUN_0010f098 *, Mtx__FUN_0010f098 *);
void FUN_00119268(s32, s32, s32, s32);
void task_characterSelectRunTask(void);
void task_add(void (*)(void), s32, char *, s32);

static inline void m34_zero(Mtx__FUN_0010f098 *m) {
    lib_memset(m, 0, sizeof(*m));
}

static inline void v3_zero(V3__FUN_0010f098 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline s32 is_off(u8 flag) {
    return flag ^ 1;
}

#ifndef HERO_COUNT /* o port carrega mais dois quando ha o disco de PSP */
#define HERO_COUNT 13
#endif

void character_select_start(void) {
    s32 i;

    for (i = 0; i < HERO_COUNT; i++) {
        if (i < 7) {
            FUN_001c0380(i);
        }
        if (FUN_001105c0(i) != 0) {
            continue;
        }
        if (is_off(D_003A5CE0[i].flag)) {
            if (i == 3 && lib_atoi(D_003A51E8 + 1) == 0xB) {
                D_004BFF80[3] = lump_get(D_003C9AE8);
            } else {
                D_004BFF80[i] = lump_get(FUN_001bf978(0, i, 0, 0));
            }
        }
    }
    D_003FA948 = D_003FABF0 - 1;
    {
        Mtx__FUN_0010f098 m;
        V3__FUN_0010f098 v;

        m34_zero(&m);
        v3_zero(&v);
        FUN_00140fb0(&m);
        FUN_00141bf0(&m, 0, 0x4000);
        FUN_00141bf0(&m, 2, 0);
        world_set_view(&v, &m);
    }
    if (D_003FA93C != 0) {
        FUN_00119268(D_003FA93C, 1, 0, 0x800);
    }
    D_003F6EC4 = 0;
    D_003FA934 = 1;
    D_003F8058 = 1;
    D_003FA938 = 0;
    task_add(task_characterSelectRunTask, 0x384, D_003C9AF8, 1);
}
