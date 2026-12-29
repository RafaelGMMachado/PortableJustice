#include "../include/function_names.h"
typedef int s32;
typedef float f32;

/* 0x38 bytes por controle; mesmo vetor de FUN_00189ff8 */
typedef struct Motor {
    s32 on;
    s32 frames;
    f32 strength;
} Motor;

typedef struct Rumble {
    char pad00[0x0C];
    Motor a;           /* 0x0C */
    char pad18[0x10];
    Motor b;           /* 0x28 */
    char pad34[0x04];
} Rumble;

extern Rumble D_005ECA50[];
void pad_stop_vibration(void);

void FUN_0018a0a8(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        D_005ECA50[i].b.strength = 0.0f;
        D_005ECA50[i].b.on = 0;
        D_005ECA50[i].b.frames = 0;
        D_005ECA50[i].a.strength = 0.0f;
        D_005ECA50[i].a.frames = 0;
        D_005ECA50[i].a.on = 0;
    }
    pad_stop_vibration();
}
