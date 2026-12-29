#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);

static inline s64 team_bit(s32 team) {
    if (team == 0) return (s64)0x8000 << 18;
    if (team == 1) return (s64)0x8000 << 20;
    if (team == 2) return (s64)0x8000 << 21;
    return team == 3 ? (s64)0x8000 << 19 : 0;
}

/* Comando de script: liga no ator o bit de time args[2] (nomes sao hipoteses). */
s32 FUN_00262580(void *ctx, s32 *args) {
    Handle h;
    s64 bit;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        bit = team_bit(args[2]);
        {
            Obj *o = FUN_00393d48(&h);
            FUN_00188fd0(o, actor_get_flags(FUN_00393d48(&h)) | bit);
        }
    }
    return 0;
}
