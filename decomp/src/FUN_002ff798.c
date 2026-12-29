#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 index; void (*fn)(void *, void *, s32); } VAdd;

typedef struct Ent {
    Obj base;
    char pad4[0x1C];
    char f20[0x20];
    s64 flags40;        /* 0x40 */
} Ent;

typedef struct Self {
    Obj base;
    char pad4[0xE8];
    s32 timer;          /* 0xEC */
    s32 count;          /* 0xF0 */
    char padF4[0x18];
    char list[4];       /* 0x10C */
} Self;

asm(".extern D_003F9CF8, 8");
extern s32 D_003F9CF8[2];
extern char D_00575A21[];
extern char D_003F9D00[];

extern s32 FUN_002ff720(Self *);
extern f32 FUN_002ca018(Self *, s32);
extern s32 lib_strcasecmp(const char *, const char *);
extern u32 FUN_00188c60(void *);
extern Ent *FUN_001846f0(s32, V3 *, s32, s32 *);
extern void * FUN_00174bc8(void *, void *, void *);
extern void FUN_00181ce8(void *);
extern void FUN_00139e98(f32, void *);
extern void FUN_001a5e98(void);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002ff2e0(Self *, s32);

static inline void *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline s32 vint(Obj *o, s32 off) {
    VInt *e = (VInt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

/* Gerador periódico de itens perto dos jogadores. Nomes são hipóteses. */
void FUN_002ff798(Self *self)
{
    if (--self->timer <= 0 && FUN_002ff720(self) < 3) {
        f32 range;
        f32 d0;
        f32 d1;

        d0 = FUN_002ca018(self, 0);
        range = 250.0f;
        d1 = FUN_002ca018(self, 1);
        if (d0 < range || d1 < range) {
            s32 *kind;
            V3 pos;
            Ent *ent;
            Obj *mgr;

            self->timer = 240;
            self->count++;
            if (!lib_strcasecmp(D_00575A21, D_003F9D00))
                self->timer = 300;
            kind = &D_003F9CF8[FUN_00188c60(self) & 1];
            pos = *vpos(&self->base, 8);
            ent = FUN_001846f0(*kind, &pos, vint(&self->base, 0x18), 0);
            mgr = vptr((Obj *)vptr(&ent->base, 0x120), 0x38);
            {
                VAdd *e = (VAdd *)(mgr->vt + 0x28);

                e->fn((char *)mgr + e->delta, ent, 1);
            }
            ent->flags40 = (ent->flags40 & 0xFF03FFFFFFFFFFFFLL) | ((s64)0x10 << 50);
            FUN_00174bc8(self->list, ent->f20, ent);
            FUN_00181ce8(ent);
            FUN_00139e98(0.08f, ent);
            FUN_001a5e98();
            if (self->count >= 3)
                FUN_00188fd0(ent, actor_get_flags(ent) | ((s64)0x8000 << 27));
            if (self->count >= 13)
                FUN_00188fd0(ent, actor_get_flags(ent) | ((s64)0x8000 << 28));
            FUN_00188fd0(ent, actor_get_flags(ent) | 0x4000000);
        }
    }
    FUN_002ff2e0(self, 0);
}
