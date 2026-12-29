/* FUN_00212618 (SpellLassoCapture): prende o alvo com a corda ou, sem alvo, recolhe a corda.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8BB4, 4");

#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { Actor *p; } Handle;

typedef struct Rope {
    char p00[8];
    f32 len;                /* 0x08 */
    char p0C[0xC];
    V3 end;                 /* 0x18 */
    char p24[0x5C];
} Rope;

typedef struct SpellLassoCapture {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    s32 f4C;                /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoCapture;

#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline f32 o_rad(Actor *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(SpellLassoCapture *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellLassoCapture *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003F8980[], D_003D8ED0[], D_003D8E40[];
extern char *D_003F8BB4;

extern Actor *handle_target(Handle *);
extern void handle_set(Handle *, Actor *);
extern s32 FUN_0013a848(Actor *, s32, f32, f32, Handle *, s32);
extern void FUN_00197400(Rope *);
extern void FUN_00197608(Rope *, s32, V2 *, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

void FUN_00212618(SpellLassoCapture *self)
{
    union { Handle h; s32 pad[4]; } tmp;
    V2 d;

    if (self->t >= self->tMax) {
        Handle *h = &self->target;

        if (self->target.p) {
            f32 x;

            self->o->f4A0 = self->f4C;
            x = stat(self, D_003F8980);
            tmp.h.p = 0;
            /* sem codigo: a dependencia em tmp mantem o sw antes do mov.s de x (ordem do sched2); forma real do C++ nao achada */
            __asm__("" : "=m"(tmp.h.p) : "m"(tmp.h.p));
            handle_set(&tmp.h, handle_target(h));
            {
                Actor *o = self->o;

                FUN_0013a848(o, level(self), x, stat(self, D_003D8ED0), &tmp.h, (s32)stat(self, D_003D8E40) - 1);
            }
        } else {
            Rope *c;

            FUN_00197400(&self->a);
            c = &self->c;
            FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8BB4, 1), self->o, 1.0f);
            {
                f32 k = o_rad(handle_target(h));

                d.x = 1.0f;
                d.y = 0.0f;
                FUN_00197608(c, 4, &d, k * 0.5f);
            }
        }
        self->t = 0;
        self->tMax = 16;
        self->state = 2;
    }
}
