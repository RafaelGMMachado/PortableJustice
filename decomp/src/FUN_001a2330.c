#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F8C, 4");
asm(".extern D_003F7FB4, 4");

typedef struct V3 { f32 x, y, z; } V3;
struct Pending {
    void *sound;
    V3 pos;
    f32 volume;
    f32 pitch;
    s32 time;
    s32 owner;
    s8 hasPos;
    s8 pad21[3];
};
extern struct Pending D_00697420[];
extern s32 D_003F7F8C;
extern s32 D_003F7FB4;
void sound_play(void *, V3 *, f32, f32, f32);

void FUN_001a2330(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        struct Pending *p = &D_00697420[i];
        if (p->time && p->time <= D_003F7F8C) {
            D_003F7FB4 = p->owner;
            sound_play(p->sound, p->hasPos ? &p->pos : 0, p->volume, p->pitch, 0.0f);
            p->time = 0;
        }
    }
    D_003F7FB4 = -1;
}
