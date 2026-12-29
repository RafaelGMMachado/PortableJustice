#include "../include/common.h"

/* O montador do jogo completa até 6 instruções o trecho entre o `return 0` e o desvio de volta para ele;
 * o build não reproduz esse caso (há outro rótulo no meio), então o nop fica explícito, só no EE. */
#ifdef __mips__
#define LOOP_PAD(x) asm volatile("nop" : : "r"(x))
#else
#define LOOP_PAD(x)
#endif

typedef struct Slot {
    char pad0[0x720];
    s32 f720;
    s32 f724;
    s32 f728;
    s8 active;
    s32 id;
} Slot;
extern Slot D_006048D8[40];

s32 FUN_0018edf8(s32 id) {
    Slot *s;
    s32 i;
    s32 active;

    if (id != 0) {
        i = id & 0xFF;
        if (D_006048D8[i].id == id) goto found;
    }
    return 0;
found:
    s = &D_006048D8[i];
    active = s->active;
    LOOP_PAD(active);
    if (active == 0 || s->f720 == 0 || s->f724 == 0) return 0;
    return 1;
}
