/* FUN_0021d690 (SpellPhaseEvade): por quadro: opacidade do dono, som e fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[4];
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0xC];
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellPhaseEvade {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    void *vt;               /* 0x2C */
    s32 snd;                /* 0x30 */
    s32 old3F4;             /* 0x34 */
    s32 count;              /* 0x38 */
} SpellPhaseEvade;
typedef SpellPhaseEvade Self;
static inline void *vp(Actor *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vi(Actor *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline void vsetf(Actor *o, s32 off, f32 v) { VE *e = VENT(o, off); ((void (*)(void *, f32))e->f)((char *)o + e->d, v); }
static inline void vseti(Actor *o, s32 off, u32 v) { VE *e = VENT(o, off); ((void (*)(void *, u32))e->f)((char *)o + e->d, v); }

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}
typedef struct Clock { s32 t; } Clock;
extern Clock D_003F736C;
extern char D_003DCFC0[];
/* cor & 0xFFFFFF com a mascara como primeiro operando do and (igual a FUN_0012cb90). */
static inline u32 rgb24(u32 c)
{
    u32 r;

#ifdef __mips__
    __asm__("and %0,%1,%2" : "=r"(r) : "r"(0xFFFFFF), "r"(c));
#else
    r = c & 0xFFFFFF;
#endif
    return r;
}
static inline void set_alpha(Actor *o, u32 c, u32 a) { vseti(vp(o, 0x138), 0x58, rgb24(c) | (a << 24)); }
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_0019f710(Self *, s32);

void SpellPhaseEvade_v4(Self *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    s32 end;
    f32 k = (f32)(D_003F736C.t - self->t0) / (f32)(self->t1 - self->t0);
    u32 c = vi(vp(self->o, 0x138), 0x50);


    set_alpha(self->o, c, (s32)(fmin_s(1.0f, k) * 255.0f));
    if (self->snd == -1) {
        self->snd = FUN_001a43f8(lump_get_entry(*self->o->names, D_003DCFC0, 1), self->o, 1.0f);
        FUN_001a36b8(self->snd);
    }
    end = self->t1;
    if (D_003F736C.t == end) {
        self->f18 = 0;
        self->o->f3E4 = 1;
        self->o->f3F8 = 1;
    }
    if (self->t1 < D_003F736C.t) {
        self->count++;
        if (self->count == 60)
            self->f28 = D_003F736C.t;
        else if (self->count >= 60)
            FUN_0019f710(self, 60);
    }
}
