/* FUN_002e6eb8: atualizacao por quadro do personagem: avalia condicoes e roda o estado atual.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0x48C];
    s32 f490;           /* 0x490 */
    char p494[8];
    s32 f49C;           /* 0x49C */
    char p4A0[8];
    s32 warned;         /* 0x4A8 */
    u32 state;          /* 0x4AC */
    char p4B0[0xC];
    s32 frames;         /* 0x4BC */
} Self;

typedef struct Team {
    char p0[0x6C];
    void *a;            /* 0x06C */
    char p70[0xB4];
    void *b;            /* 0x124 */
} Team;

typedef Obj *(*ObjFn)(void *);
typedef void (*SetFn)(void *, f32);
typedef f32 (*FltFn)(void *);

extern Team D_006C2D60;
extern s64 actor_get_flags(void *);
extern f32 FUN_002cb830(Self *);
extern s32 FUN_002cc2a0(Self *);
extern void FUN_002e65d0(Self *);
extern void FUN_002e6e08(Self *);
extern void FUN_002e7190(Self *);
extern void ScriptActor_v23(Self *);
extern void FUN_002e7ba0(Self *);
extern void FUN_002e7938(Self *);
extern void FUN_002e7a78(Self *);
extern void FUN_002e79a0(Self *);
extern void FUN_002e79e8(Self *);
extern void FUN_002e7cf0(Self *);
extern void FUN_002e7d50(Self *);
extern void FUN_002e7df8(Self *);
extern void FUN_002e7fb8(Self *);
extern void FUN_002e8298(Self *);
extern void FUN_002e85f0(Self *);
extern void FUN_002e8740(Self *);
extern void FUN_002e89b8(Self *);
extern void FUN_002e8e78(Self *);
extern void FUN_002e9038(Self *);
extern void FUN_002e98f0(Self *);
extern void FUN_002ea558(Self *);
extern void FUN_002ea5c0(Self *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline Obj *slot42(Self *o) { return CALL(ObjFn, o, 42); }
static inline Obj *slot41(Self *o) { return CALL(ObjFn, o, 41); }
static inline void set14(Obj *o, f32 v) { ((SetFn)o->vt[14].f)((char *)o + o->vt[14].d, v); }
static inline f32 get11(Obj *o) { return CALL(FltFn, o, 11); }

void boss_GorillaGrodd_v23(Self *self)
{
    set14(slot42(self), 1.0f);
    self->frames++;
    if ((actor_get_flags(self) & 0x800000) || get11(slot41(self)) <= 0.0f) {
        if (self->state != 12)
            FUN_002ea558(self);
    }
    if (FUN_002cb830(self) <= 0.15f && !self->warned) {
        self->warned = 1;
        FUN_002e6e08(self);
    }
    if ((actor_get_flags(D_006C2D60.a) & 0x800000) && (actor_get_flags(D_006C2D60.b) & 0x800000) && self->state != 13)
        FUN_002e7cf0(self);
    if (FUN_002cc2a0(self) && !self->f490 && self->state != 7 && self->state != 8)
        FUN_002e79a0(self);
    switch (self->state) {
    case 0: FUN_002e7938(self); break;
    case 1: FUN_002e7a78(self); break;
    case 2: FUN_002e7df8(self); break;
    case 3: FUN_002e79e8(self); break;
    case 6: FUN_002e85f0(self); break;
    case 4: FUN_002e7fb8(self); break;
    case 5: FUN_002e8298(self); break;
    case 7: FUN_002e89b8(self); break;
    case 10: FUN_002e98f0(self); break;
    case 8: FUN_002e8e78(self); break;
    case 9: FUN_002e9038(self); break;
    case 11: FUN_002e8740(self); break;
    case 12: FUN_002ea5c0(self); break;
    case 13: FUN_002e7d50(self); break;
    }
    if (self->f49C)
        FUN_002e7190(self);
    else
        ScriptActor_v23(self);
    FUN_002e65d0(self);
    FUN_002e7ba0(self);
}
