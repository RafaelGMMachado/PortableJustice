/* FUN_002096a0 (SpellFlashBang): atordoa quem está na caixa em volta do dono (alcance e tempo vêm da tabela da
 * magia). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellFlashBang {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    f32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    void *model;            /* 0x30: granada */
    void *anim;             /* 0x34 */
    s32 ev38;               /* 0x38: evento do arremesso */
    s32 ev3C;               /* 0x3C: evento do som */
    s32 t0;                 /* 0x40: quadro do arremesso */
} SpellFlashBang;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_sub(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }
static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(SpellFlashBang *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellFlashBang *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003D8EA0[], D_003F8978[];
extern struct { s64 v; } D_003F7D88;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00182890(BYREF(V3), BYREF(V3), Owner **, s32);
extern s64 actor_get_flags(void *);
extern void FUN_0011f010(void *, s32);

void FUN_002096a0(SpellFlashBang *self)
{
    Owner *list[40];
    V3 lo;
    V3 hi;
    V3 ext;
    V3 r0;
    V3 r1;
    s64 saved;
    f32 range;
    s32 n;
    Owner **p;

    lib_memset(list, 0, sizeof(list));
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    v3_copy(&hi, o_pos(self->o));
    v3_copy(&lo, &hi);
    range = stat(self, D_003F8978);
    v3_set(&r0, 12.0f, 12.0f, 12.0f);
    v3_mul(&ext, &r0, range);
    v3_sub(&lo, &ext);
    v3_set(&r1, 12.0f, 12.0f, 12.0f);
    v3_mul(&ext, &r1, range);
    v3_add(&hi, &ext);
    saved = D_003F7D88.v;
    D_003F7D88.v = 0x800000;
    FUN_00182890(BYREF_ARG(lo), BYREF_ARG(hi), list, 0x28);
    D_003F7D88.v = saved;
    n = stat(self, D_003D8EA0) * 60.0f;
    for (p = list; *p; p++) {
        Owner *t = *p;

        if (t && !(actor_get_flags(t) & 0x800000) && (actor_get_flags(t) & ((s64)0x8000 << 21)) && !(actor_get_flags(t) & 0x200))
            FUN_0011f010(t, n);
    }
}
