#include "../include/function_names.h"
typedef int s32;

typedef struct { s32 a; s32 value; } Res;
typedef struct { const void *vt; const char *names[9]; s32 ids[9]; char pad4C[0xC]; s32 sel; } Menu;
typedef struct { char pad[0xB54]; Menu a; char padBB0[0xD84 - 0xBB0]; Menu b; } Self;

extern const char D_003CEA18[];
extern const char *D_003A56D8[];
extern const char *D_003A5700[];
extern s32 D_003F78D4;
extern Res *lump_find_entry(s32 pool, const char *name, s32 flag);

void HUDPauseMessage_v21(Self *self)
{
    s32 i;

    self->a.vt = D_003CEA18;
    for (i = 0; i < 9; i++) {
        self->a.ids[i] = lump_find_entry(D_003F78D4, D_003A56D8[i], 1)->value;
        self->a.names[i] = D_003A56D8[i];
    }
    self->b.vt = D_003CEA18;
    for (i = 0; i < 9; i++) {
        self->b.ids[i] = lump_find_entry(D_003F78D4, D_003A5700[i], 1)->value;
        self->b.names[i] = D_003A5700[i];
    }
    self->b.sel = self->a.sel = -1;
}
