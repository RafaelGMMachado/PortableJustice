/* FUN_0026d4a8: golpe num objeto quebrável: avança o estágio de dano e, no último, explode e solta os itens do
 * mapa de bits do modelo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* vtable do g++ 2.95: deslocamento até o objeto completo e função de typeinfo */
typedef struct VT { s16 off; s16 pad; void *ti; } VT;

typedef struct Prop {
    char *vt;               /* 0x00 */
    char p04[0xC4];
    s16 stages;             /* 0xC8 */
    s16 stage;              /* 0xCA */
    char pCC[0x1D];
    s8 blast;               /* 0xE9 */
    char pEA[0xE];
    s32 fF8;                /* 0xF8 */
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
typedef s32 (*PFIP)(void *, void *);
typedef void (*PFR)(V3 *, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define MODEL(o) VCALL(PFP, o, 0x138)

typedef struct { u32 s; } Seed;
extern Seed D_003F7280;

extern f32 sqrtf(f32);
extern u32 FUN_00188c60(void *);
#ifdef __mips__
extern void FUN_00155c80(V3, f32, void *, void *, void *, s32);
#else
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
#endif
#ifdef __mips__
extern void floor_sprite_add_rotated(V3, s16, s32, s32, s32, f32);
#else
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
#endif
extern void FUN_0026e818(void *, s32);
extern void FUN_0026ef58(void *);
extern void FUN_0026f730(void *);
extern void FUN_0026f100(void *, void *, V3 *);
extern void *EffectFrozen_type(void);
extern s32 FUN_001819b8(void);
extern s32 FUN_001819c0(void);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *PhProp_construct_0029e2f0(void *, V3, f32, s32, s32, s64, s32, s32);
#else
extern Item *PhProp_construct_0029e2f0(void *, BYREF(V3), f32, s32, s32, TargetMask, s32, s32);
#endif
extern void FUN_0029eac8(void *, s32);
extern void FUN_0029e7b0(void *, s32);
extern void FUN_0029d0b8(void *, s32);
extern void FUN_0029d108(void *, s32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void DummyActor_type(void);
extern void GameObject_type(void);

static inline void *cast(char *p)
{
    VT *vt = *(VT **)p;
    return lib_dynamic_cast(vt->ti, (void *)DummyActor_type, 1, p + vt->off, (void *)GameObject_type, p);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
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

void FUN_0026d4a8(Prop *self, void *other, f32 dt)
{
    V3 v;
    V3 from;
    V3 t;
    V3 t2;
    f32 force;

    if (self->stage < self->stages) {
        {
            s32 n = VCALL(PFI, MODEL(self), 0x40);

            if (n == 0) n = 1; else n *= 2;
            VCALLF(PFVI, MODEL(self), 0x48, n);
        }
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        v3_set(&from, 0.0f, 0.0f, 0.0f);
        force = 0.0f;
        if (other && !cast(other)) {
            FUN_0026f100(self, other, &from);
            force = dt * 3.0f + 121.0f;
            if (force > 300.0f)
                force = 300.0f;
        }
        self->stage++;
        if (self->stage == self->stages) {
            s32 left, flag, limit, bit;
            u64 mask;

            if (self->blast > 0) {
                {
                    t = *POS(self);
#ifdef __mips__
                    FUN_00155c80(t, self->blast, 0, 0, 0, 0);
#else
                    FUN_00155c80(BYREF_ARG(t), self->blast, 0, 0, 0, 0);
#endif
                }
                {
                    V3 *a = POS(self);
                    V3 *b = POS(self);
                    f32 z = VCALL(PFF, MODEL(self), 0x80);
                    f32 r;

                    v3_set(&t, a->x, b->y, z);
                    r = VCALL(PFF, self, 0x28) * 1.5f;
                    if (r < 24.0f)
                        r = 24.0f;
                    else if (r > 80.0f)
                        r = 80.0f;
#ifdef __mips__
                    floor_sprite_add_rotated(t, FUN_00188c60(self), 15, 0, 0, r);
#else
                    floor_sprite_add_rotated(BYREF_ARG(t), FUN_00188c60(self), 15, 0, 0, r);
#endif
                }
            }
            FUN_0026e818(self, 0);
            left = 5;
            limit = 1;
            FUN_0026ef58(self);
            FUN_0026f730(self);
            mask = VCALL(PFL, MODEL(self), 0x30);
            flag = VCALLF(PFIP, VCALL(PFP, self, 0x150), 0x20, EffectFrozen_type()) != 0;
            {
                s32 a = FUN_001819b8();
                s32 b = FUN_001819c0();

                if (!((f32)a / ((f32)b - 1.0f) > 0.8f))
                    limit = 0;
            }
            for (bit = 0; mask; mask >>= 1, bit++) {
                if (mask & 1) {
                    Item *item;

                    if (limit && left < 0)
                        break;
                    {
                        f32 one = 1.0f;
                        void *mem = FUN_0017b380(0x248);
                        s32 a, b;

                        left--;
                        t = *POS(self);
                        a = VCALL(PFI, MODEL(self), 0x10);
                        b = VCALL(PFI, MODEL(self), 0x20);
#ifdef __mips__
                        item = PhProp_construct_0029e2f0(mem, t, one, a, b, (s64)1 << bit, 0x832E, 0);
#else
                        item = PhProp_construct_0029e2f0(mem, BYREF_ARG(t), one, a, b, (s64)1 << bit, 0x832E, 0);
#endif
                        VCALLF(PFVI, MODEL(item), 0x58, VCALL(PFI, MODEL(self), 0x50));
                        {
                            f32 k = VCALL(PFF, VCALL(PFP, self, 0x150), 0x68);

                            if (flag)
                                k = one;
                            item->f188 = k;
                        }
                    }
                    if (self->blast && !(FUN_00188c60(self) & 3))
                        FUN_0029eac8(item, 1);
                    if (other && !cast(other)) {
                        v3_dif(&t, POS(item), &from);
                        v = t;
                        v3_norm(&v);
                        v3_scale(&v, force);
                        item->vx = v.x + spread();
                        item->vy = v.y + spread();
                    } else {
                        {
                            char *o_ = VCALL(PFP, self, 0x118);
                            VE *e_ = VENT(o_, 0x28);
                            ((PFR)e_->f)(&t, o_ + e_->d);
                        }
                        {
                            V3 *a = POS(item);
                            V3 *b = POS(self);

                            v3_dif(&t2, a, b);
                        }
                        v = t2;
                        v3_norm(&v);
                        v3_scale(&v, 121.0f);
                        v.x += t.x * 0.5f + spread() * 0.5f;
                        v.y += t.y * 0.5f + spread() * 0.5f;
                        item->vx = v.x;
                        item->vy = v.y;
                    }
                    FUN_0029e7b0(item, 0x241);
                    if (VCALL(PFI, self, 0x168)) {
                        FUN_0029d0b8(item, 0);
                        FUN_0029d108(item, 0x3C);
                    }
                }
            }
        } else if (self->fF8) {
            FUN_0026ef58(self);
        }
    }
}
