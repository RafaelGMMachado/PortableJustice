/* Estado do canal i: 0 quando livre, senao o valor com o bit 0 ligado. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x18];
    s32 count;
    char pad1C[8];
    s32 value;
    char pad28[0x4C];
    s32 flags;
    char pad78[0x16C];
    s32 pending;
} Chan;

extern Chan D_0069ACD0[];
extern s32 D_0069B2C0[];
extern void FUN_001a0e20(s32, s32, s32);

s32 stream_state(s32 i)
{
    FUN_001a0e20(0x50, 0, 0);
    if (D_0069B2C0[i * 4] != D_0069B2C0[i * 4 + 1]) {
        return D_0069ACD0[i].value | 1;
    }
    if (D_0069ACD0[i].count > 0) {
        return D_0069ACD0[i].value | 1;
    }
    if (D_0069ACD0[i].pending > 0) {
        s32 f = D_0069ACD0[i].flags;

        if (f & 8) {
            return 0;
        }
        return f | 1;
    }
    return 0;
}
