#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef int s32;
#define HW(a) ((volatile s32 *)((volatile char *)0 + (a)))
struct O { char pad[0x48]; char *f48; char pad4c[4]; s32 f50; s32 cnt; };
asm(".extern D_003F7CD8, 4");
extern s32 D_003F7CD8;

void scratchpad_load(struct O *o) {
    if (++o->cnt == 1) {
        char *a3 = o->f48;
        if (a3 != 0) {
            s32 n = o->f50;
            if (n != 0) {
                s32 d = D_003F7CD8;
#ifndef __mips__
                /* No PC, a cópia da memória para o scratchpad é direta. */
                __builtin_memcpy(EE_SCRATCHPAD(d), a3, (n + 0xF) >> 4 << 4);
#else
                *HW(0x1000E010) = 0x200;
                *HW(0x1000D410) = (s32)a3;
                *HW(0x1000D480) = d;
                *HW(0x1000D420) = (n + 0xF) >> 4;
                asm volatile("sync");
                *HW(0x1000D400) = 0x100;
                asm volatile("sync");
                if (!(*HW(0x1000E010) & 0x200)) {
                    while (!(*HW(0x1000E010) & 0x200)) {
                }
                }
                asm volatile("sync.p");
#endif
            }
        }
    }
}
