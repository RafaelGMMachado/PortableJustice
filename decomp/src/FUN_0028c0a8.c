#include "../include/function_names.h"
#include "../include/common.h"

typedef struct In28C0A8 {
    char pad[8];
    f32 f8;
} In28C0A8;

typedef struct O28C0A8 {
    char pad[4];
    In28C0A8 *p4;
    u32 f8;
} O28C0A8;

typedef struct Handle { void *p; } Handle;

extern char D_003E4618[];
extern s32 FUN_001acb98(void *, void *);
extern s32 FUN_001acd30(s32, void *, void *);
extern void FUN_00163408(f32, f32, s32, void *, s32, s32, s32, s32, s32);
extern s32 handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);

static inline void h_init(Handle *h, void *src)
{
    h->p = 0;
    handle_set(h, handle_target(src));
}

void PsychicPulseEffect_v6(O28C0A8 *self, char *a1, s32 a2, s32 a3, s32 t0)
{
    Handle h[1];
    void *p;
    s32 fl;

    h_init(h, a1 + 0x5C);
    p = handle_target(h);
    list_free_all(h);
    fl = 0x08020060;
    if (p != 0) {
        if (FUN_001acb98(p, D_003E4618)) fl = 0x08020160;
        FUN_001acd30(a2, p, D_003E4618);
    }
    FUN_00163408(self->p4->f8, self->p4->f8, a2, a1, (self->f8 & 0x100) ? (fl | 0x800) : fl, 0, a3, t0, 0);
}
