#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6E5C, 2");

typedef struct Pad { s32 f0; s32 on; s32 f8; s32 held; s32 pressed; } Pad;
typedef struct Q { u8 f0; u8 n; u8 p2[2]; s32 e[8]; } Q;

extern u16 D_003F6E5C;
extern Pad *pad_input(s32);
extern void FUN_00111370(Q *);
extern void FUN_00111458(Q *);

static inline void push(Q *q, s32 m) { q->e[q->n++] = m; FUN_00111458(q); }
static inline s32 mask(Pad *e) { return e->pressed & D_003F6E5C; }

void FUN_001113a8(Q *q)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Pad *e = pad_input(i);

        if (e->on != 0) {
            if (e->pressed & 4)
                FUN_00111370(q);
            if (e->held & 4) {
                s32 m = mask(e);

                if (m != 0) {
                    q->e[q->n++] = m;
                    FUN_00111458(q);
                }
            }
        }
    }
}
