/* FUN_00270540: golpe num objeto quebravel: antes do ultimo estagio so solta lascas; no ultimo explode, lanca
 * fagulhas para os dois lados e solta os pedacos do modelo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Ref { char p0[0xC]; s32 fC; } Ref;
typedef struct H { Ref *p; } H;

typedef struct Prop {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p6[0xC2];
    s16 stages;             /* 0x0C8 */
    s16 stage;              /* 0x0CA */
    char pCC[0x150];
    s8 lascas;              /* 0x21C */
} Prop;

typedef struct Hit {
    char p0[4];
    H quem;                 /* 0x04 */
    f32 dano;               /* 0x08 */
    char pC[4];
    s32 flags;              /* 0x10 */
} Hit;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct { u32 s; } Seed;
extern Seed D_003F7280;
extern u32 D_003F7278;
extern char D_003E36F8[], D_003E3718[], D_003E3728[];

extern void Breakable_v30(Prop *, Hit *);
extern void *handle_target(H *);
extern void FUN_00270248(Prop *, void *, f32);
extern void FUN_002719a8(Prop *, s32, s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00142c98(s32);
#ifdef __mips__
extern void FUN_00156ab8(V3 *, V3 *, f32, s32, s32);
#else
extern void FUN_00156ab8(V3 *, V3 *, s32, s32, f32);
#endif
extern u32 FUN_00188c60(void *);
#ifdef __mips__
extern void floor_sprite_add_rotated(V3, s16, s32, s32, s32, f32);
#else
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
#endif
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_0017da20(void *, s32);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void *PhProp_construct_0029e2f0(void *, V3, f32, void *, void *, s64, s32, s32);
#else
extern void *PhProp_construct_0029e2f0(void *, BYREF(V3), f32, void *, void *, TargetMask, s32, s32);
#endif
extern void FUN_0029eac8(void *, s32);

static inline void *vget(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vgetf(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
static inline V3 *o_pos(void *o) { return vget(o, 0x8); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_dec(V3 *r, V3 *a) { r->x -= a->x; r->y -= a->y; r->z -= a->z; }

static inline s32 h_valid(H *h)
{
    s32 r = 0;

    if (h->p)
        r = h->p->fC != 0;
    return r;
}

static inline s32 irnd(void)
{
    D_003F7280.s = D_003F7280.s * 0x19660D + 0x3C6EF35F;
    return D_003F7280.s >> 16;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void BreakableCar_v30(Prop *self, Hit *hit)
{
    V3 pos;
    V3 p;
    V3 dir;
    V3 frente;
    V3 tras;
    V3 off;
    f32 dano;
    void *quem;
    s32 i;

    Breakable_v30(self, hit);
    dano = hit->dano;
    quem = 0;
    if (h_valid(&hit->quem))
        quem = handle_target(&hit->quem);
    if (quem && self->stage != self->stages) {
        if (hit->flags & 0x10)
            return;
        FUN_00270248(self, quem, dano);
        if (self->lascas >= 3) {
            if (!(irnd() & 3))
                FUN_002719a8(self, irnd() & 3, 0);
        }
    } else if (self->stage == self->stages) {
        f32 dez = 10.0f;

        pos = *o_pos(self);
        p = pos;
        p.z += vgetf(self, 0x38) * 0.75f;
        {
            f32 c = FUN_00142d50(self->yaw);
            f32 s = FUN_00142c98(self->yaw);

            v3_set(&dir, c, -s, 0.0f);
        }
        v3_set(&frente, dir.x * dez, dir.y * dez, dir.z);
        v3_scale(&tras, &dir, -10.0f);
        v3_set(&off, dir.x * 18.0f, dir.y * 18.0f, dir.z);
        v3_inc(&p, &off);
#ifdef __mips__
        FUN_00156ab8(&p, &frente, dez, 0, 0x23);
#else
        FUN_00156ab8(&p, &frente, 0, 0x23, dez);
#endif
        v3_scale(&off, &dir, 36.0f);
        v3_dec(&p, &off);
#ifdef __mips__
        FUN_00156ab8(&p, &tras, dez, 0, 0x23);
#else
        FUN_00156ab8(&p, &tras, 0, 0x23, dez);
#endif
        {
            V3 *a = o_pos(self);
            V3 *b = o_pos(self);
            f32 z = vgetf(vget(self, 0x138), 0x80);

            v3_set(&off, a->x, b->y, z);
#ifdef __mips__
            floor_sprite_add_rotated(off, FUN_00188c60(self), 15, 0, 0, 140.0f);
#else
            floor_sprite_add_rotated(BYREF_ARG(off), FUN_00188c60(self), 15, 0, 0, 140.0f);
#endif
        }
        for (i = 0; i < 4; i++)
            FUN_002719a8(self, i, 1);
        {
            void *malha = lump_get_entry(D_003E36F8, D_003E3718, 1);
            void *tex;
            s32 n = 0;

            tex = lump_get_entry(D_003E36F8, D_003E3728, 1);
            while (FUN_0017da20(malha, n)) {
                void *mem = FUN_0017b380(0x248);
                V3 onde;
                void *item;

                onde = *o_pos(self);
#ifdef __mips__
                item = PhProp_construct_0029e2f0(mem, onde, 1.0f, malha, tex, (s64)1 << n, 0x832E, 0);
#else
                item = PhProp_construct_0029e2f0(mem, BYREF_ARG(onde), 1.0f, malha, tex, (s64)1 << n, 0x832E, 0);
#endif
                if ((s32)(rnd() % 100) < 75)
                    FUN_0029eac8(item, 1);
                n++;
            }
        }
    }
}
