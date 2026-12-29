#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct { void *p; } Handle;
typedef struct Self {
    char *vt;
    char pad4[0x484];
    s32 f488;
    char pad48C[0x10];
    s32 started;
    s32 timer;
    char snd4A4[0x44];
    char snd4E8[0x44];
    s32 alt;
} Self;

extern void *D_003FBB98[];
extern Handle D_003FBB98h asm("D_003FBB98");
extern struct { u32 seed; } D_003F7278;
extern char D_003EA3A0[];
extern char D_003EA3B0[];
extern char D_003EA360[];
extern char D_003EA3C0[];

extern s32 StandardSlave_v10(s32 *);
extern s32 FUN_002caf98(Self *, char *);
extern void FUN_001a5b60(char *, Self *);
extern void FUN_001a5bd0(char *);
extern void FUN_001a5a38(char *, char *, V3 *, f32);
extern s32 FUN_002cb710(f32);
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void ScriptActor_v23(Self *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, s32 *, void *);

static inline void *vget(void *p, s32 off)
{
    Obj *o = (Obj *)p;
    VE *e = (VE *)(o->vt + off);
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vgetf(void *p, s32 off)
{
    Obj *o = (Obj *)p;
    VE *e = (VE *)(o->vt + off);
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void play(char *name, char *bank, Self *self, f32 vol)
{
    V3 p = *(V3 *)vget(self, 0x8);

    FUN_001a5a38(name, bank, &p, vol);
}

/* Som do inimigo ao entrar no estado e repetido depois de um tempo (nomes sao hipoteses). */
void boss_WMLeaderCritter_v23(Self *self)
{
    s32 active = StandardSlave_v10(&self->f488);
    char *snd = self->alt ? self->snd4A4 : self->snd4E8;

    if (FUN_002caf98(self, D_003EA3A0) || FUN_002caf98(self, D_003EA3B0))
        FUN_001a5b60(snd, self);
    else
        FUN_001a5bd0(snd);
    if (!self->started) {
        if (active) {
            self->started = 1;
            play(D_003EA360, D_003EA3C0, self, 1.0f);
            self->timer = 0;
        }
    }
    if (active) {
        s32 limit = 0x78;

        if (++self->timer > limit) {
            f32 vol = 1.0f;

            if (FUN_002cb710(vol)) {
                D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
                if ((s32)((D_003F7278.seed >> 16) % 100u) < 50) {
                    play(D_003EA360, D_003EA3C0, self, vol);
                    self->timer = 0;
                }
            }
        }
    }
    if (D_003FBB98[0] && (actor_get_flags(handle_target(&D_003FBB98h)) & 0x800000)) {
        f32 a = vgetf(vget(self, 0x148), 0x58);
        f32 b = vgetf(vget(self, 0x148), 0x58);

        FUN_00163408(a, b, self, self, 0, 0, 0, 0, 0);
    }
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 21));
    {
        V3 p = *(V3 *)vget(self, 0x8);
    }
    ScriptActor_v23(self);
}
