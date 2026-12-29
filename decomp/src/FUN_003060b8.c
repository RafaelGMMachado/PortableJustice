#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad00[0x18]; s16 delta; s16 pad1A; void (*fn)(void *, s32); } Vt;
typedef struct { u8 pad00[8]; Vt *vt; } Part;
typedef struct { s32 id; u8 pad004[0x10C]; Part *part[8]; u8 pad130[4]; s32 cur; } Obj;

static inline s32 out(s32 i) { return i >= 8; }

void GuardianAttackState_v4(Obj *self)
{
    s32 i = self->cur;

    if (i >= 0 && !out(i)) {
        Part *p = self->part[i];
        p->vt->fn((char *)p + p->vt->delta, self->id);
    }
}
