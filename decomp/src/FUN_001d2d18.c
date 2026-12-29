/* FUN_001d2d18: inicia o golpe ou a reacao do heroi e programa a duracao do estado (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Track {
    f32 time;
    f32 speed;
    f32 weight;
    f32 fade;
    char pad10[4];
    s16 flag;
    char pad16[0xA];
} Track;

typedef struct Ctl {
    char pad0[4];
    s8 count;                   /* 0x04 */
    char pad5[0xB];
    Track track[1];             /* 0x10 */
} Ctl;

typedef struct Entry {
    s32 p0;
    void *anim;
} Entry;

typedef struct Hero {
    VEnt *vt;                   /* 0x000 */
    u16 angle;                  /* 0x004 */
    char pad6[0xA2];
    Ctl ctl;                    /* 0x0A8 */
    char padD8[0x12A];
    s16 aim;                    /* 0x202 */
    char pad204[0x5C];
    void *set;                  /* 0x260 */
    char pad264[0x104];
    s32 ally;                   /* 0x368 */
    char pad36C[0x8C];
    s32 busy;                   /* 0x3F8 */
    char pad3FC[0x330];
    void *slots[22];            /* 0x72C */
    s32 slot;                   /* 0x784 */
    s32 pad788;
    s32 state;                  /* 0x78C */
} Hero;

typedef struct Self {
    Hero *hero;                 /* 0x00 */
    s32 p4;
    s32 end;                    /* 0x08 */
    s32 pC;
    s32 next;                   /* 0x10 */
    s32 step;                   /* 0x14 */
} Self;

typedef Obj *(*GetFn)(void *self);
typedef void (*ScaleFn)(void *self, f32 v);
typedef void (*ThrowFn)(void *self, void *hero, V3 *v);
typedef s32 (*ReadyFn)(void *self, s32 arg);

asm(".extern D_003F736C, 16");
extern s32 D_003F736C;
asm(".extern D_003F737C, 16");
extern f32 D_003F737C;
extern s32 D_003F7AE0;
extern s32 D_003FAA60[];
extern const char D_003D7F50[];
extern const char D_003D7F80[];
extern const char D_003D7F98[];
extern const char D_003D7FC8[];

extern void debug_print(s32 level, const char *fmt, ...);
extern void FUN_001cd850(Hero *h, s32 v);
#ifdef __mips__
extern u32 actor_get_flags(Hero *h);
#else
extern long long actor_get_flags(Hero *h); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(Hero *h, u32 v);
#else
extern void FUN_00188fd0(Hero *h, long long v);
#endif
extern void FUN_001caf90(Hero *h, s32 v);
extern void FUN_001ca728(Hero *h);
extern void FUN_00170dc8(s32 mgr, Hero *h);
extern void FUN_00135668(Hero *h);
extern void *lump_get_entry(void *set, const char *name, s32 v);
extern f32 FUN_00142c98(s16 angle);
extern f32 FUN_00142d50(s16 angle);
extern void FUN_001d9660(Hero *h);
extern s32 FUN_001c8d40(Hero *h, void *anim);
extern void *FUN_0016a1b0(void);
extern void FUN_0016b408(void *p);
extern void FUN_0016b428(void *p);
#ifdef __mips__
extern void FUN_00106a88(Ctl *ctl, void *anim, s32 flags, f32 blend);
#else
extern void FUN_00106a88(f32 blend, Ctl *ctl, void *anim, s32 flags);
#endif
extern s32 FUN_001085f8(void *anim);

#define VCALL(T, o, n) ((T)(o)->vt[n].fn)
#define VTHIS(o, n) ((char *)(o) + (o)->vt[n].delta)

static inline Obj *body(Hero *h)
{
    return VCALL(GetFn, h, 35)(VTHIS(h, 35));
}

static inline void scale(Obj *o, f32 v)
{
    VCALL(ScaleFn, o, 14)(VTHIS(o, 14), v);
}

static inline void speed(Obj *o, f32 v)
{
    VCALL(ScaleFn, o, 10)(VTHIS(o, 10), v);
}

static inline void rest(Hero *h)
{
    Obj *s = h->slots[h->slot];
    VEnt *e = &(*(VEnt **)((char *)s + 0xC))[5];

    if (((ReadyFn)e->fn)((char *)s + e->delta, 0))
        h->state = 0;
}

void PlayerStateDeath_v1(Self *self)
{
    s32 k = 9;
    f32 one;
    Hero *h;
    Ctl *ctl;
    Obj *o;
    void *anim;
    s32 i;

    debug_print(2, D_003D7F50, D_003F736C);
    one = 1.0f;
    FUN_001cd850(self->hero, 3);
    FUN_00188fd0(self->hero, actor_get_flags(self->hero) | 0x800000);
    self->hero->busy = 1;
    ctl = &self->hero->ctl;
    FUN_001caf90(self->hero, 0);
    FUN_001ca728(self->hero);
    FUN_00170dc8(D_003F7AE0, self->hero);
    scale(VCALL(GetFn, self->hero, 42)(VTHIS(self->hero, 42)), one);
    if (D_003FAA60[0] & 0x400) {
        V3 v;
        VEnt *e;
        char *p;
        f32 x, y;

        FUN_00135668(self->hero);
        anim = lump_get_entry(*(void **)self->hero->set, D_003D7F80, 1);
        if (!anim) {
            debug_print(0x800, D_003D7F98);
            rest(self->hero);
            return;
        }
        o = body(self->hero);
        e = &o->vt[6];
        p = (char *)o + e->delta;
        x = FUN_00142c98(self->hero->aim) * 64.0f;
        y = FUN_00142d50(self->hero->aim) * 64.0f;
        v.x = x;
        v.y = y;
        v.z = one;
        ((ThrowFn)e->fn)(p, self->hero, &v);
    } else {
        s16 d;

        h = self->hero;
        d = (u16)h->aim - h->angle;
        if (d >= -0x5FFF && d < 0x6000) {
            if ((u16)(d + 0x6000) <= 0x4000)
                k = 12;
            else if ((u16)(d + 0x2000) <= 0x4000)
                k = 10;
            else
                k = 11;
        }
        anim = ((Entry *)h->set)[k].anim;
        if (!anim) {
            debug_print(0x800, D_003D7FC8, k);
            rest(self->hero);
            return;
        }
        speed(body(h), D_003F737C * -3.0f / 60.0f);
        FUN_001d9660(self->hero);
    }
    if (!FUN_001c8d40(self->hero, anim)) {
        if (ctl->count >= 5) {
            for (i = 4; i < ctl->count; i++) {
                ctl->track[i].flag = 0;
                ctl->track[i].fade = -1.0f / 12.0f;
                ctl->track[i].time = 0.0f;
                ctl->track[i].speed = -1.0f / 12.0f;
                if (ctl->track[i].weight > 1.0f)
                    ctl->track[i].weight = 1.0f;
            }
        }
    }
    if (self->hero->ally == 0)
        FUN_0016b408(FUN_0016a1b0());
    else
        FUN_0016b428(FUN_0016a1b0());
#ifdef __mips__
    FUN_00106a88(ctl, anim, 0x806, 0.02f);
#else
    FUN_00106a88(0.02f, ctl, anim, 0x806);
#endif
    self->end = D_003F736C + FUN_001085f8(anim);
    self->next = D_003F736C + FUN_001085f8(anim) / 4;
    self->step = 0;
}
