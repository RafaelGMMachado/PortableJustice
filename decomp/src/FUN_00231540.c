/* FUN_00231540 (SpellGrinders): atualizacao por quadro. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F8E4C, 4");

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Mat33 { f32 m[9]; } Mat33;
typedef struct Mat34 { V3 x, y, z, p; } Mat34;
/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x38C];
    char f6F8[0x138];       /* 0x6F8 */
    Comp *f830;             /* 0x830 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Model { char p00[0x4A]; s8 f4A; } Model;
typedef struct Handle { void *p; } Handle;
/* luz com emissor preso */
typedef struct Emit { s32 f0; s32 on; char p08[0x28]; V3 pos; char p3C[0x34]; } Emit;
typedef struct Light { char p00[0x58]; Emit e; } Light;
typedef struct SpellGrinders {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 fxA;                /* 0x44 */
    s32 fxB;                /* 0x48 */
    s32 fxC;                /* 0x4C */
    Model *model;           /* 0x50 */
    void *tex;              /* 0x54 */
    char p58[4];
    char mtx[0x30];         /* 0x5C */
    f32 size;               /* 0x8C */
    s32 tStart;             /* 0x90 */
    s32 len;                /* 0x94 */
    s32 snd;                /* 0x98 */
    V3 tipA;                /* 0x9C */
    V3 tipB;                /* 0xA8 */
    Handle target;          /* 0xB4 */
    s32 hit;                /* 0xB8 */
    s32 oldHit;             /* 0xBC */
    Light lightA;           /* 0x0C0 */
    Light lightB;           /* 0x188 */
    s32 count;              /* 0x250 */
} SpellGrinders;
typedef SpellGrinders Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern s32 D_003F736C;
extern char *D_003F8E4C;
extern char D_003DE648[], D_003DE698[];
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_00231818(Self *);
extern s32 FUN_00231938(Self *);
extern s32 spell_grinders_hit(Self *);
extern signed char player_pad_index(s32);
extern s32 FUN_001ccca8(s32);
extern void FUN_00189ff8(s32, f32, f32);
extern s32 FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001d2628(void *);
extern s32 FUN_0019f428(Self *, s32);
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void c_10(Comp *c) { VE *e = VENT(c, 0x10); ((void (*)(void *))e->f)((char *)c + e->d); }

void SpellGrinders_v4(Self *self, BYREF_PARAM(V3, pos), s16 ang)
{ BYREF_LOCAL(V3, pos)
    s32 lv = level(self) - 1;

    c_10(self->o->f830);
    if (D_003F736C >= self->tStart) {
        if (self->snd == -1) {
            self->snd = FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8E4C, 1), self->o, 1.0f);
            FUN_001a36b8(self->snd);
        }
        FUN_00231818(self);
        if (FUN_00231938(self)) {
            s32 pad = player_pad_index(self->o->f368);

            if (!FUN_001ccca8(self->o->f368))
                FUN_00189ff8(pad, 0.25f, 0.3f);
            self->size = ((f32)lv * 1.5f + 6.0f) * 1.5f;
            if (spell_grinders_hit(self)) {
                self->hit = 1;
                if (!self->oldHit) {
                    void *a = lump_get_entry(*self->o->names, D_003DE698, 1);

                    if (a)
                        FUN_00106a88(0.3f, self->o->pool, a, 0x803);
                }
                self->size *= 1.5f;
            } else {
                self->hit = 0;
                if (self->oldHit == 1) {
                    void *a = lump_get_entry(*self->o->names, D_003DE648, 1);

                    if (a)
                        FUN_00106a88(0.3f, self->o->pool, a, 0x803);
                }
            }
            self->oldHit = self->hit;
        }
    }
    self->f42 = ang;
    self->count++;
    if (self->count == 60) {
        self->f28 = D_003F736C;
    } else if (self->count >= 31) {
        if (FUN_001d2628(self->o->f6F8))
            spell_end(self);
        else if (self->count >= 60 && !FUN_0019f428(self, 0))
            spell_end(self);
    }
}
