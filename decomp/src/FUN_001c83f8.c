/* FUN_001c83f8: golpe com dano dado pelo chamador: aplica, solta o efeito e devolve se a vida mudou (irmã da FUN_001c7b58). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Ent { char *vt; s16 yaw; char p6[0x362]; s32 id; };
struct Slot { s32 kind; char p4[0xB4]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern char D_004C0120[];
extern struct Slot D_006C2D60[];

extern s32 FUN_00111718(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_00166388(void);
extern s32 FUN_00167d10(void);
extern s64 actor_get_flags(void *);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
extern s32 FUN_001ca4f0(void *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline f32 life(struct Ent *o) { return vflt(vget(o, 0x148), 0x58); }

s32 FUN_001c83f8(struct Ent *me, struct Ent *who, u32 flags, V3 *at, f32 lo, f32 hi)
{
    V3 pos;
    V3 d;
    s32 r, ok;
    u32 kind;
    f32 before;

    if (actor_get_flags(me) & 8)
        return 0;
    kind = 1;
    if (FUN_00111718(D_004C0120)) {
        hi = vflt(vget(who, 0x148), 0x48) / FUN_00166388() + 10.0f;
        lo = hi;
    }
    if (!(flags & 0x7C1F0000))
        kind |= 0x4000000;
    r = 1;
    before = life(who);
    ok = FUN_00163408(lo, hi, who, me, kind | flags, 0, 0, 0, at);
    if (before == life(who))
        r = 0;
    if (ok) {
        v3set(&pos, 0.0f, 0.0f, 0.0f);
        v3set(&d, 0.0f, 0.0f, 0.0f);
        d.x = FUN_00142c98(me->yaw);
        d.y = FUN_00142d50(me->yaw);
        d.z = 0.0f;
        pos.x = POS(me)->x + d.x * 40.0f;
        pos.y = POS(me)->y + d.y * 40.0f;
        pos.z = POS(me)->z + 50.0f;
        if (D_006C2D60[me->id].kind == 3 && FUN_00167d10() == 11 && FUN_001ca4f0(me) <= 0)
            FUN_001ad6f8(&pos, 20, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
        else if (D_006C2D60[me->id].kind == 11 && FUN_001ca4f0(me) <= 0)
            FUN_001ad6f8(&pos, 21, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
        else
            FUN_001ad6f8(&pos, 1, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
        return r;
    }
    return 0;
}
