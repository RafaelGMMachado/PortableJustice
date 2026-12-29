/* FUN_002f4a20: fase de invocacao de um chefe: aviso, deslocamento de entrada e saida, criaturas de dois tipos por
 * tempo e escolha da proxima etapa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Slot { Any *obj; char p4[0xB4]; } Slot;
typedef struct Game { char p0[0x6C]; Slot s[2]; } Game;

typedef struct Self {
    char p0[0x490];
    s32 timer;              /* 0x490 */
    char p494[0xC];
    union {
        struct { s32 phase, step; } s;
        s64 key;
    } u;                    /* 0x4A0 */
    char p4A8[0x34];
    s32 n0;                 /* 0x4DC */
    s32 n1;                 /* 0x4E0 */
    s32 done0;              /* 0x4E4 */
    s32 done1;              /* 0x4E8 */
    V3 shift;               /* 0x4EC */
    char p4F8[0x1C];
    s32 f514;               /* 0x514 */
} Self;

asm(".extern D_003FBD3C, 4");
extern s32 D_003FBD3C;
extern s32 D_003F7368;
extern u32 D_003F7278;
extern Game D_006C2D60;
extern char D_003E8D48[], D_003E8D58[], D_003E8D68[], D_003E8B98[];

extern void FUN_002cae10(Self *, char *);
extern void FUN_002f33a8(char *);
extern s32 FUN_002f3370(void);
extern void *FUN_0017b380(s32);
extern void *boss_Bee_construct(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001ccca8(s32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001b5610(s32, BYREF(V3), f32);
extern void *FUN_001846f0(char *, BYREF(V3), s16, s32);
extern s32 FUN_002cb710(f32);
extern s32 FUN_002f64e8(Self *);
extern void FUN_002f5160(Self *);
extern void FUN_002f5df0(Self *);
extern void FUN_002f4950(Self *);

static inline V3 *getpos(void *o)
{
    VE *e = &((Any *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}
static inline s32 lt(s32 a, s32 b) { return a < b; }
static inline Any **obj_slot(s32 i)
{
    Game *g = &D_006C2D60;
    Slot *s = g->s;

    return &s[i].obj;
}

void FUN_002f4a20(Self *self)
{
    V3 v;
    V3 t1;
    V3 t2;
    s32 step0 = 10;
    s32 step1 = 6;

    if (self->u.key != (((s64)0xC000 << 18) | 3))
        step1 = 0x3F;
    if (self->timer >= 60) {
        s32 t = self->timer - 60;

        if (t == 0) {
            FUN_002cae10(self, D_003E8D48);
            FUN_002f33a8(D_003E8D58);
            if (self->u.key == (((s64)0x8000 << 17) | 1) && FUN_002f3370())
                FUN_002f33a8(D_003E8D68);
        }
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        self->shift = v;
        if (!lt(t, 0) && lt(t, 40)) {
            f32 k = t / 40.0f;

            v3_set(&t1, -13.0f, 0.0f, 0.0f);
            v3_scale(&v, &t1, k);
            self->shift = v;
        } else if (!lt(t, 40) && lt(t, 130)) {
            v3_set(&v, -13.0f, 0.0f, 0.0f);
            self->shift = v;
        } else if (!lt(t, 130) && lt(t, 150)) {
            f32 k = 1.0f - (t - 130) / 20.0f;

            v3_set(&t2, -13.0f, 0.0f, 0.0f);
            v3_scale(&v, &t2, k);
            self->shift = v;
        }
    }
    {
    s32 i;
    for (i = 0; i < self->n0; i++) {
        if (self->timer == 190 + i * step0) {
            boss_Bee_construct(FUN_0017b380(0x428));
            if (i == self->n0 - 1)
                self->done0 = 1;
        }
    }
    }
    {
    s32 i;
    for (i = 0; i < self->n1; i++) {
        if (self->timer == 190 + i * step1) {
            u8 p = lt(rnd() % 100, 50) ^ 1;
            s32 p2 = p ^ 1;
            Any **slot = obj_slot(p);
            Any **slot2;
            Any *o;
            s32 j;

            if (*slot && !(actor_get_flags(*slot) & 0x800000) && !FUN_001ccca8(p)) {
                o = *slot;
            } else {
                slot2 = obj_slot(p2);
                if (*slot2 && !(actor_get_flags(*slot2) & 0x800000) && !FUN_001ccca8(p2))
                    o = *slot2;
                else
                    o = D_006C2D60.s[0].obj;
            }
            v = *getpos(o);
            for (j = 0; j < 10; j++) {
                s16 ang = FUN_00188c60(self);
                f32 h;

                {
                f32 x = v.x + FUN_00142c98(ang) * 6.0f * FUN_00188c88(self);
                f32 y = v.y + FUN_00142d50(ang) * 6.0f * FUN_00188c88(self);
                t1.x = x;
                t1.y = y;
                t1.z = 360.0f;
                }
                h = FUN_001b5610(D_003F7368, BYREF_ARG(t1), 22.0f);
                if (!(h < -50.0f) && !(h > 20.0f)) {
                    void *e = FUN_001846f0(D_003E8B98, BYREF_ARG(t1), 0, 0);

                    FUN_00188fd0(e, actor_get_flags(e) | ((s64)0x8000 << 28));
                    break;
                }
            }
            if (i == self->n1 - 1)
                self->done1 = 1;
        }
    }
    }
    if (self->done0 && self->done1 && FUN_002cb710(0.5f)) {
        s32 total = D_003FBD3C;
        s32 n = FUN_002f64e8(self);
        s32 a = 0;
        s32 b = 0;

        switch (self->u.s.phase) {
        case 1:
            switch (self->u.s.step) {
            case 1: a = 1; break;
            case 3: a = 3; break;
            }
            break;
        case 2:
            switch (self->u.s.step) {
            case 1: a = 5; break;
            case 3: a = 8; break;
            }
            break;
        case 3:
            switch (self->u.s.step) {
            case 2: break;
            case 1: a = 3; break;
            case 3: b = 6; break;
            }
            break;
        }
        if (total <= a && n <= b) {
            self->f514 = 0;
            switch (self->u.s.phase) {
            case 1:
                switch (self->u.s.step) {
                case 1:
                    FUN_002f5160(self);
                    self->u.s.step++;
                    break;
                case 3:
                    FUN_002f5df0(self);
                    break;
                }
                break;
            case 2:
                switch (self->u.s.step) {
                case 1:
                    FUN_002f5160(self);
                    self->u.s.step++;
                    break;
                case 3:
                    FUN_002f5df0(self);
                    break;
                }
                break;
            case 3:
                switch (self->u.s.step) {
                case 2:
                    FUN_002f4950(self);
                    break;
                case 1:
                    FUN_002f4950(self);
                    break;
                case 3:
                    FUN_002f5df0(self);
                    break;
                }
                break;
            }
        }
    }
}
