#include "../include/function_names.h"
#include "../include/common.h"

/* Inicia o golpe de um herói: escolhe a animação pelo tipo, calcula velocidade e duração. */

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Anim {
    char pad00[0xC];
    void *pC;
} Anim;

typedef struct Slot {
    s32 i0;
    void *res;
} Slot;

typedef struct Sub {
    char pad00[0xC];
    VEnt *vt;            /* 0x0C */
} Sub;

typedef struct Hero {
    VEnt *vt;
    char pad04[0xC];
    u8 b10;              /* 0x10 */
    char pad11[0x6C - 0x11];
    s32 i6C;             /* 0x6C */
    char pad70[0xA8 - 0x70];
    char pool[0x1B4 - 0xA8];
    Anim *anim;          /* 0x1B4 */
    char pad1B8[0x260 - 0x1B8];
    Slot *tab;           /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 idx;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 i3DC;            /* 0x3DC */
    char pad3E0[0x72C - 0x3E0];
    Sub *subs[22];       /* 0x72C */
    s32 sub;             /* 0x784 */
    s32 i788;
    s32 i78C;            /* 0x78C */
} Hero;

typedef struct Info {
    s32 type;
    char pad04[0x80 - 4];
    f32 f80;
    char pad84[0xB8 - 0x84];
} Info;

typedef struct Block {
    char data[0x5AC];
} Block;

typedef struct Self {
    Hero *hero;          /* 0x00 */
    s32 start;           /* 0x04 */
    s32 end;             /* 0x08 */
    s32 i0C;
    Anim *anim;          /* 0x10 */
    s32 h14;
    s32 h18;
    s32 h1C;
    s32 i20;
    s32 i24;
    s32 i28;
    u8 count;            /* 0x2C */
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 slot;             /* 0x30 */
    u8 pad31;
    s16 h32;
    char pad34[0x42 - 0x34];
    u8 b42;
    u8 b43;
    u8 b44;
    u8 b45;
    u8 b46;
    u8 b47;
    s32 dur;             /* 0x48 */
    s32 i4C;
    u8 kind;             /* 0x50 */
    u8 pad51[3];
    f32 speed;           /* 0x54 */
    f32 base;            /* 0x58 */
    s32 i5C;
} Self;

extern Info D_006C2D60[];
extern Block D_006C1DF8[];
extern struct Clock { s32 now; } D_003F736C;
extern s32 D_006C2ED0[];
extern char D_003D7C18[];
extern char *D_003A6638[];

extern void handle_set(void *, void *);
extern void FUN_001ca228(void *, f32);
extern s32 FUN_001ca4f0(void *);
extern s32 FUN_001be480(void *, s16 *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_001d1130(Self *, void *, s32);
extern void FUN_001d15b0(Self *);
extern void debug_print(s32, const char *, ...);
extern void *Power_BuffSpeedBurst_type(void);

static inline void *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_001ce040(Self *self, s32 kind, s32 combo)
{
    Info *info = &D_006C2D60[self->hero->idx];
    s32 first;
    s32 anim;
    s32 i;
    void *res;

    self->i5C = 0;
    self->i20 = 0;
    self->b2E = 0;
    self->b45 = 1;
    self->b2F = 1;
    self->i4C = -1;
    handle_set(&self->h1C, 0);
    D_006C2ED0[0] = 0;
    self->b2D = 0;
    self->b47 = 0;
    if (info->type == 2) {
        if (vint(vobj(self->hero, 39), 8) & 1) {
            self->hero->b10 >>= 1;
        }
        {
            void *o = vobj(self->hero, 39);
            VEnt *e = &((Obj *)o)->vt[9];

            ((void (*)(void *, s32))e->fn)((char *)o + e->delta, 0);
        }
        self->hero->i6C = 0;
    }
    if (kind == 6) {
        first = self->hero->i3DC ? 0x5B : 0x2C;
    } else if (kind == 7) {
        first = self->hero->i3DC ? 0x4F : 0x19;
        self->i24 = 1;
    } else if (kind == 1) {
        first = self->hero->i3DC ? 0x5F : 0x36;
    } else {
        first = self->hero->i3DC ? 0x63 : 0x3A;
    }
    anim = first;
    self->anim = 0;
    {
        s32 *h = &self->h14;

        asm("" : : "r"(h)); /* barreira vazia: fixa a ordem do agendamento */
        handle_set(h, 0);
    }
    handle_set(&self->h18, 0);
    FUN_001ca228(self->hero, 0.0f);
    {
        Hero *h = self->hero;

        if (h->anim != 0) {
            self->anim = h->anim;
            handle_set(&self->h14, h->anim->pC);
        }
    }
    self->count = 0;
    for (i = first; i < first + 4; i++) {
        if (self->hero->tab[i].res != 0) {
            self->count++;
        }
    }
    if (self->hero->i3DC == 0) {
        if (kind == 1) {
            anim = (D_003F736C.now & 1) + 0x36;
        } else if (kind == 2) {
            anim = (D_003F736C.now & 1) + 0x3A;
        }
    }
    self->base = info->f80;
    if (info->type == 4) {
        Obj *x = vobj(self->hero, 42);
        VEnt *e = &x->vt[4];

        if (((s32 (*)(void *, void *))e->fn)((char *)x + e->delta, Power_BuffSpeedBurst_type()) == 0) {
            if (FUN_001ca4f0(self->hero) == 4 || FUN_001ca4f0(self->hero) == 1) {
                self->base *= 1.5f;
            }
        } else {
            self->base *= 2.0f;
            if (FUN_001ca4f0(self->hero) == 4 || FUN_001ca4f0(self->hero) == 1) {
                self->base = info->f80 * 1.75f;
            }
        }
    }
    self->speed = self->base * vfloat(vobj(self->hero, 42), 13);
    self->kind = kind;
    self->slot = anim;
    res = self->hero->tab[anim].res;
    self->start = D_003F736C.now;
    if (res == 0) {
        debug_print(0x40000, D_003D7C18, D_003A6638[first], first);
        res = self->hero->tab[anim].res;
        first = anim;
        if (res == 0) {
            debug_print(0x40000, D_003D7C18, D_003A6638[first], first);
            self->end = D_003F736C.now + 1;
            self->dur = -1;
            goto done;
        }
    }
    self->b2D = FUN_001be480(&D_006C1DF8[self->hero->idx], &self->h32, first);
    self->i4C = (s32)((f32)self->h32 / self->speed);
    self->end = (s32)((f32)FUN_001085f8(res) / self->speed) + D_003F736C.now;
    self->dur = self->end - D_003F736C.now;
    FUN_00106938(self->hero->pool, res, 0x802, 0.1f, 0.1f);
    FUN_001d1130(self, res, first);
done:
    FUN_001d15b0(self);
    self->b44 = 0;
    self->b43 = 0;
    self->b42 = 0;
    self->b46 = 0;
    if (combo != 0) {
        Hero *h = self->hero;
        Sub *s = h->subs[h->sub];
        VEnt *e = &s->vt[5];

        if (((s32 (*)(void *, s32))e->fn)((char *)s + e->delta, 1)) {
            h->i78C = 1;
        }
    }
}
