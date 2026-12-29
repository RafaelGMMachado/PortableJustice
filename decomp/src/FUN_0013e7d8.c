#include "../include/function_names.h"
#include "../include/common.h"

/* EffectResurrectActor::Update: quando a animacao termina, refaz o ator do zero. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

typedef struct Emit { s32 f0; s32 f4; char *vt; s32 fC; s16 f10; s16 f12; } Emit;
typedef struct Res { s32 f0; H h; char *vt; } Res;
typedef struct Clip { char p0[6]; u16 flags; } Clip;

extern char D_003B57D8[];
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void ScriptFunction_construct_0019d028(void *, void *);
extern void ScriptFunction_destroy(void *, s32);
extern void FUN_00258288(void *);

static inline void emit_copy(Emit *m, void *src)
{
    ScriptFunction_construct_0019d028(m, src);
    m->vt = D_003B57D8;
    m->fC = 0;
    m->f12 = 0;
}
static inline void emit_dtor(Emit *m)
{
    m->vt = D_003B57D8;
    ScriptFunction_destroy(m, 2);
}
#define VC2(o, off, a, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((void (*)(void *, void *, s32))e_->f)(o_ + e_->d, a, b); })

s32 EffectResurrectActor_v2(Res *self)
{
    Emit a, b;
    char *o;
    s32 state, color, ang;
    s64 flags;

    if (VC(Clip *, VC(void *, VC(void *, handle_target(&self->h), 0x120), 0x40), 0x58)->flags & 0x80) {
    o = handle_target(&self->h);
    state = VC(s32, VC(void *, VC(void *, o, 0x120), 0x38), 0x40);
    color = VC(s32, VC(void *, o, 0x138), 0x40);
    ang = VC(s32, o, 0x18);
    emit_copy(&a, VC(void *, VC(void *, VC(void *, o, 0x120), 0x50), 0x28));
    emit_copy(&b, VC(void *, VC(void *, VC(void *, o, 0x120), 0x58), 0x28));
    flags = (actor_get_flags(o) & ((s64)0xF000 << 21)) | ((s64)0x8000 << 16);
    VC(void, o, 0xB0);
    VC(void, VC(void *, o, 0x118), 0x8);
    VC(void, VC(void *, o, 0x120), 0x8);
    VC1(void, VC(void *, VC(void *, o, 0x120), 0x38), 0x8, void *, o);
    VC(void, VC(void *, VC(void *, o, 0x120), 0x60), 0x8);
    VC(void, VC(void *, VC(void *, o, 0x120), 0x68), 0x8);
    VC(void, VC(void *, VC(void *, o, 0x120), 0x50), 0x8);
    VC(void, VC(void *, VC(void *, VC(void *, o, 0x120), 0x50), 0x30), 0x8);
    VC(void, VC(void *, VC(void *, o, 0x120), 0x58), 0x8);
    VC(void, VC(void *, VC(void *, VC(void *, o, 0x120), 0x58), 0x30), 0x8);
    VC1(void, VC(void *, o, 0x128), 0x8, void *, o);
    VC1(void, VC(void *, o, 0x130), 0x8, void *, o);
    VC(void, VC(void *, o, 0x138), 0x8);
    VC(void, VC(void *, o, 0x140), 0x8);
    VC(void, VC(void *, o, 0x148), 0x8);
    VC(void, VC(void *, o, 0x150), 0x8);
    FUN_00258288(o);
    VC1(void, VC(void *, o, 0x138), 0x48, s32, color);
    VC1(void, o, 0x20, s32, ang);
    if (state & 4)
        VC2(VC(void *, VC(void *, o, 0x120), 0x38), 0x28, o, 22);
    else
        VC2(VC(void *, VC(void *, o, 0x120), 0x38), 0x28, o, 21);
    VC1(void, VC(void *, VC(void *, o, 0x120), 0x50), 0x20, Emit *, &a);
    VC1(void, VC(void *, VC(void *, o, 0x120), 0x58), 0x20, Emit *, &b);
    FUN_00188fd0(o, flags);
    DESTROY(self);
    emit_dtor(&b);
    emit_dtor(&a);
    return 0;
    }
    return 1;
}
