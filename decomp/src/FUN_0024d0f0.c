/* FUN_0024d0f0: atualizacao por quadro do projetil: persegue o alvo, solta o rastro e, no fim da vida,
 * toca a animacao ou explode. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;
typedef struct Ref { char p0[0xC]; s32 fC; } Ref;
typedef struct H { Ref *p; } H;

typedef struct Proj {
    char p0[8];
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    char p10[0x1C];
    char *vt;           /* 0x2C */
    void *o;            /* 0x30 */
    H target;           /* 0x34 */
    char p38[0x10];
    f32 f48;            /* 0x48 */
    s32 t4C;            /* 0x4C */
    s32 t50;            /* 0x50 */
    s32 t54;            /* 0x54 */
    f32 f58;            /* 0x58 */
    char p5C[0x14];
    f32 f70;            /* 0x70 */
    f32 f74;            /* 0x74 */
    char p78[0x14];
    s32 f8C;            /* 0x8C */
} Proj;

typedef void *(*PFP)(void *);
typedef void (*PFV)(void *);
typedef void (*PFPos)(void *, s32, V3 *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);

    return ((PFP)e->f)((char *)o + e->d);
}

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern f32 D_003FB55C;
extern s32 D_003A9DE8[];
extern char D_003F8978[], D_003F90F8[];
extern char D_003E0BE0[], D_003E0C10[], D_003E0C20[], D_003E0C60[], D_003E0FD0[];

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, s32, f32);
extern void *handle_target(H *);
extern double lib_fptodp(f32);
extern void debug_print(s32, char *, ...);
extern void FUN_0024c4b8(Proj *, s32);
extern void FUN_0024c960(Proj *);
extern void FUN_0024ca18(Proj *);
extern void FUN_0024d4b8(Proj *);
extern s32 FUN_0024ddd8(Proj *);
extern void FUN_0024df98(Proj *);
extern void FUN_0024e078(Proj *);

static inline s32 h_valid(H *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->fC != 0;
    return r;
}

static inline s32 level_of(s32 l)
{
    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power(Proj *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level_of(self->level)]);
}

void SpellSGFlyingStrike_v4(Proj *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    if (D_003F736C < self->t50) {
        if (h_valid(&self->target)) {
            void *o = self->o;
            VE *e = VENT(o, 0x180);
            char *p = (char *)o + e->d;
            V3 t = *o_pos(handle_target(&self->target));

            ((PFPos)e->f)(p, 0, &t);
        }
    }
    if (D_003F736C == self->t50)
        FUN_0024c960(self);
    if (D_003F736C >= self->t50 - 7) {
        if (self->f8C == 0 && self->t54 == 0)
            FUN_0024d4b8(self);
        if (D_003F736C <= self->t50) {
            FUN_0024ca18(self);
        } else {
            FUN_0024c4b8(self, 0);
            FUN_0024ca18(self);
            if (self->f8C != 0 && self->f70 < self->f74)
                FUN_0024e078(self);
            if (self->t54 != 0)
                self->f48 *= D_003FB55C;
            if (self->f48 > 2.5f) {
                if (FUN_0024ddd8(self) == 0 && self->t54 == 0)
                    FUN_0024df98(self);
            }
            if (self->t54 != 0) {
                if (self->t54 <= D_003F736C) {
                    VE *e;

                    FUN_001f4ba0(self->o, 0, D_003E0FD0, 1, 0x806, 0, 0.2f);
                    e = (VE *)(self->vt + 0x10);
                    ((PFV)e->f)((char *)self + e->d);
                }
            } else {
                f32 limit = power(self, D_003F8978) * 8.0f;
                s32 early = D_003F736C < self->t4C + 0xB4;

                if (!early || limit < self->f58) {
                    debug_print(0x40, D_003E0BE0, !early ? D_003F90F8 : D_003E0C10);
                    debug_print(0x40, D_003E0C20, lib_fptodp(self->f58),
                                 lib_fptodp(power(self, D_003F8978)), 8.0, lib_fptodp(limit));
                    debug_print(0x40, D_003E0C60, D_003F736C, self->t4C, 0xB4, self->t4C + 0xB4);
                    FUN_0024df98(self);
                }
            }
        }
    }
}
