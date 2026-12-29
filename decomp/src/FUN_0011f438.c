#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFOI)(void *, void *, s32);
typedef void (*PFI)(void *, s32);
typedef struct { s16 d; s16 i; s32 (*f)(void *); } VInt;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Handle { void *ref; } Handle;

typedef struct Self {
    s32 f0;
    Handle h;               /* 0x04 */
    char *vt;               /* 0x08 */
    s32 fC;
    s32 f10;                /* 0x10 */
    char pad14[0xC];
    char m20[0x30];         /* 0x20 */
    char m50[4];            /* 0x50 */
} Self;

extern char D_003B5160[];
extern void *handle_target(Handle *h);
extern void FUN_00108510(void *p, s32 flags);
extern void StandardModel_destroy(void *p, s32 flags);
extern void Effect_destroy(Self *self, s32 flags);
extern void FUN_0017b3b0(void *p);

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return e->f((char *)o + e->d);
}

static inline s32 vint(void *o, s32 off)
{
    VInt *e = (VInt *)(*(char **)o + off);
    return e->f((char *)o + e->d);
}

void EffectStunned_destroy(Self *self, s32 flags)
{
    self->vt = D_003B5160;
    {
        void *o = vcall(vcall(handle_target(&self->h), 0x120), 0x38);
        VE *e = VENT(o, 0x38);
        char *obj = (char *)o + e->d;

        ((PFOI)e->f)(obj, handle_target(&self->h), 8);
    }
    if (self->f10) {
        void *o = vcall(handle_target(&self->h), 0x130);
        VE *e = VENT(o, 0x18);
        char *obj = (char *)o + e->d;

        ((PFI)e->f)(obj, vint(vcall(handle_target(&self->h), 0x130), 0x20) & 0xFE);
    }
    FUN_00108510(self->m50, 2);
    StandardModel_destroy(self->m20, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
