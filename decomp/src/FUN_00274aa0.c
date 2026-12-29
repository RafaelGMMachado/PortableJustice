#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFC)(void *, s32);
typedef void (*PFP)(void *, void *);
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Actor {
    char *vt;
    char pad4[0x1CC];
    s64 flags1D0;           /* 0x1D0 */
    char pad1D8[8];
    f32 f1E0;               /* 0x1E0 */
    f32 f1E4;               /* 0x1E4 */
} Actor;

extern s64 actor_get_flags(Actor *a);
extern void FUN_00188fd0(Actor *a, s64 flags);
extern void FUN_00181ce8(Actor *a);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern void FUN_001a43f8(void *a, Actor *b, f32 c);
extern void *FUN_001889d8(Actor *a, char *name, s32 c);
extern void *level_script_get(void);
extern void *FUN_00380ef8(void *p);

extern char D_003F9718[];
extern char D_003E39A8[];
extern char D_003E39C0[];
extern Actor *D_003F7D94;

static inline void *get_sub(Actor *a)
{
    VE *e = VENT(a, 0x138);
    return e->f((char *)a + e->d);
}

static inline void sub_color(Actor *a, s32 off, s32 color)
{
    void *s = get_sub(a);
    VE *e = VENT(s, off);
    ((PFC)e->f)((char *)s + e->d, color);
}

static inline void self_call(Actor *a, s32 off, s32 v)
{
    VE *e = VENT(a, off);
    ((PFC)e->f)((char *)a + e->d, v);
}

static inline void send(void *o, void *arg)
{
    VE *e = VENT(o, 0x20);
    ((PFP)e->f)((char *)o + e->d, arg);
}

void Creature_v51(Actor *self, s32 effects)
{
    void *r;

    FUN_00188fd0(self, actor_get_flags(self) & (s32)0xFF7FFDFF);
    FUN_00181ce8(self);
    self->flags1D0 |= 0x200000;
    self->f1E0 = self->f1E4;
    if (effects) {
        sub_color(self, 0x58, 0x32FF8000);
        sub_color(self, 0x68, (s32)0x96FF8000);
        FUN_001a43f8(lump_get_entry(D_003F9718, D_003E39A8, 1), self, 1.0f);
    }
    self_call(self, 0x188, 0);
    r = FUN_001889d8(self, D_003E39C0, 0);
    if (r != 0) {
        D_003F7D94 = self;
        send(FUN_00380ef8(level_script_get()), r);
        D_003F7D94 = 0;
    }
}
