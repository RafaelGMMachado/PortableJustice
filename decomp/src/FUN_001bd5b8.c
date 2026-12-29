#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F8584, 4");
asm(".extern D_003F857C, 1");
asm(".extern D_003F858C, 4");
asm(".extern D_003F8588, 4");

struct A30 { char p0[4]; u8 f4; char p5[0x23]; s32 f28; char p2c[4]; };
struct B44 { char p[0x44]; };

extern u8 D_003F857C;
extern s32 D_003F8584;
extern s32 D_003F8588;
extern s32 D_003F858C;
extern s32 D_003FB168[1];
extern s32 D_003FB178[1];
extern struct A30 D_006BF160[];
extern struct B44 D_006BD318[];

extern void pathfinding_reset(void);
extern void FUN_00173278(struct B44 *);

void world_reset_state(void) {
    s32 i;
    s32 j;

    pathfinding_reset();
    D_003F8584 = 0;
    D_003F857C = 1;
    i = 0;
    D_003F858C = 0;
    D_003F8588 = 0;
    D_003FB178[0] = 0;
    do {
        D_006BF160[i].f28 = 0;
        D_006BF160[i].f4 = 0;
        i++;
    } while (i < 0x40);
    j = 0;
    do {
        char *t;
        s32 off = j * 0x44;
        j++;
        FUN_00173278((struct B44 *)(off + (char *)D_006BD318));
        *(s32 *)((char *)D_006BD318 + off - 4) = 0;
        *(s32 *)((char *)D_006BD318 + off - 8) = 0;
    } while (j < 0x10);
    D_003FB168[0] = 0;
}
