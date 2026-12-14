/* FUN_002e1340: casada; `frameSelf` e `meio` (achados pelo permuter) fixam a0/a1 no `% secs(8.0f)`. */
#include "../include/common.h"

typedef struct { s32 v[3]; } Ids;

typedef struct Self {
    char pad0[0x58];
    s32 frame;              /* 0x58 */
    s32 pad5C;
    s32 since;              /* 0x60 */
    s32 active;             /* 0x64 */
    s32 pressed;            /* 0x68 */
} Self;

extern Ids D_003E7EA0;
/* contador de quadros; como membro de struct para o acesso não sair pelo $gp */
extern struct { s32 v; } D_003F736C;
asm("");

s32 FUN_002cb710(f32 secs);
void FUN_00184458(s32 id, s32 *out, s32 count);
void FUN_002e14d0(Self *self, s32 a);
void FUN_002e1740(Self *self, s32 a);
void FUN_002e1870(Self *self, s32 a);

static inline s32 secs(f32 s) { return (s32)(s * 60.0f); }
static inline s32 imod(s32 a, s32 b) { return a % b; }

void FUN_002e1340(Self *self, s32 mode)
{
    if (!self->active)
        return;
    if (FUN_002cb710(1.0f)) {
        s32 found = 0;
        Ids ids = D_003E7EA0;
        s32 i;

        for (i = 0; i < 3; i++) {
            s32 out[0x20];

            FUN_00184458(ids.v[i], out, 0x20);
            if (out[0]) {
                found = 1;
                break;
            }
        }
        if (self->pressed) {
            if (!found) {
                self->pressed = 0;
                self->since = D_003F736C.v;
            }
        } else if (found) {
            self->pressed = 1;
        }
    }
    if (self->pressed)
        return;
    if (mode == 1) {
        s32 now = D_003F736C.v;
        s32 t = imod(now - self->since, secs(8.0f));
        s32 meio = 0x78;
        Self *frameSelf = self;
        if (t == 0) {
            self->frame = (frameSelf->frame + 1) % 2;
        } else if (t == meio) {
            FUN_002e14d0(self, 1);
        }
    } else {
        FUN_002e1870(self, mode);
        FUN_002e1740(self, mode);
    }
}
