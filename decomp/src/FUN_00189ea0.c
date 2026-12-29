/* FUN_00189ea0: inicia os dois controles. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 a;
    s32 b;
} PadAxis;

typedef struct {
    char data[0x38];
} Pad;

extern char D_003D1D30[];
extern Pad D_005ECA50[2];
extern PadAxis D_005ECAC0[2];
extern void debug_print(s32 level, const char *fmt, ...);
extern void pad_open_ports(void);
extern void *lib_memset(void *dst, s32 c, s32 n);
extern void FUN_00189f50(void);
extern void pad_read_all(void);

void FUN_00189ea0(void)
{
    s32 i;

    debug_print(2, D_003D1D30);
    pad_open_ports();
    for (i = 0; i < 2; i++) {
        lib_memset(&D_005ECA50[i], 0, sizeof(Pad));
        lib_memset(&D_005ECAC0[i], 0, sizeof(PadAxis));
    }
    FUN_00189f50();
    pad_read_all();
}
