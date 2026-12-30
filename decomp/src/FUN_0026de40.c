/* FUN_0026de40: solta um pedaco do ator para cada bit do mapa do modelo, espalhando-os (irma de FUN_0026d4a8).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Prop {
    char *vt;
    char p04[0x104];
    s32 quando;             /* 0x108 */
} Prop;

typedef struct Item {
    char *vt;               /* 0x000 */
    char p004[0xF0];
    f32 vx, vy;             /* 0x0F4 */
    char p0FC[0x8C];
    f32 f188;               /* 0x188 */
} Item;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef u64 (*PFL)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVI)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define MODEL(o) VCALL(PFP, o, 0x138)

typedef struct { u32 s; } Seed;
extern Seed D_003F7280;
extern s32 D_003F736C;

extern f32 sqrtf(f32);
extern s64 actor_get_flags(void *);
extern s32 FUN_0017da20(void *, s32);
extern void FUN_0026f100(void *, void *, V3 *);
extern s32 FUN_001819b8(void);
extern s32 FUN_001819c0(void);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *PhProp_construct_0029e2f0(void *, V3, f32, s32, s32, s64, s32, s32);
#else
extern Item *PhProp_construct_0029e2f0(void *, BYREF(V3), f32, s32, s32, TargetMask, s32, s32);
#endif
extern void FUN_00188d68(V3 *, void *);
extern void FUN_0029e7b0(void *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_norm(V3 *v)
{
    v3_scale(v, 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
}
static inline s32 irnd(void)
{
    D_003F7280.s = D_003F7280.s * 0x19660D + 0x3C6EF35F;
    return D_003F7280.s >> 16;
}
static inline f32 frnd(void) { return irnd() * (1.0f / 65536.0f); }
static inline f32 spread(void) { return (frnd() - 0.5f) * 313.0f; }
void FUN_0026de40(Prop *self, void *other)
{
    V3 v;
    V3 from;
    V3 t;
    s32 antes;
    s32 bit;
    u64 mask;

    if (D_003F736C - self->quando < 20 && !(actor_get_flags(self) & 0x800000))
        return;
    {
        s32 a = FUN_001819b8();
        s32 b = FUN_001819c0();

        if ((f32)a / ((f32)b - 1.0f) > 0.8f)
            return;
    }
    self->quando = D_003F736C;
    if (!FUN_0017da20(VCALL(PFP, MODEL(self), 0x10), 2))
        return;
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    v3_set(&from, 0.0f, 0.0f, 0.0f);
    bit = 0;
    FUN_0026f100(self, other, &from);
    antes = VCALL(PFI, MODEL(self), 0x40);
    VCALLF(PFVI, MODEL(self), 0x48, 4);
    for (mask = VCALL(PFL, MODEL(self), 0x30); mask; mask >>= 1, bit++) {
        if ((s32)(mask & 1)) {
            Item *item;

            {
                f32 one = 1.0f;
                void *mem = FUN_0017b380(0x248);
                s32 a, b;

                a = VCALL(PFI, MODEL(self), 0x10);
                b = VCALL(PFI, MODEL(self), 0x20);
#ifdef __mips__
                item = PhProp_construct_0029e2f0(mem, from, one, a, b, (s64)1 << bit, 0x832E, 0);
#else
                item = PhProp_construct_0029e2f0(mem, BYREF_ARG(from), one, a, b, (s64)1 << bit, 0x832E, 0);
#endif
            }
            item->f188 = VCALL(PFF, VCALL(PFP, self, 0x150), 0x68);
            VCALLF(PFVI, MODEL(item), 0x58, VCALL(PFI, MODEL(self), 0x50));
            FUN_00188d68(&t, self);
            v = t;
            v3_norm(&v);
            v3_scale(&v, 2.0f);
            item->vx = v.x + spread();
            item->vy = v.y + spread();
            FUN_0029e7b0(item, 0x241);
        }
    }
    VCALLF(PFVI, MODEL(self), 0x48, antes);
}
