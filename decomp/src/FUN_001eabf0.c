#include "../include/function_names.h"
asm(".extern D_003F8A10, 4");
#include "../include/common.h"

/* Power::EffectShapeShift::EffectShapeShift: guarda as animacoes do heroi e troca o corpo. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

typedef struct Anim { s32 a; s32 b; } Anim;
typedef struct Actor {
    char *vt;
    char p4[0x68];
    s32 f6C;                /* 0x06C */
    char p70[0x38];
    char mix[0x1B8];        /* 0xA8 */
    Anim *anim;             /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x14];
    s32 f3F4;               /* 0x3F4 */
    char p3F8[0xA4];
    s32 f49C;               /* 0x49C */
    char p4A0[0x258];
    char f6F8[0x138];       /* 0x6F8 */
    void *glow;             /* 0x830 */
} Actor;
typedef struct Shift {
    s32 f0;
    H h;
    char *vt;               /* 0x008 */
    Actor *owner;           /* 0x00C */
    Anim anim[107];         /* 0x010 */
    char p368[8];
    s32 start;              /* 0x370 */
    s32 end;                /* 0x374 */
    s32 f378[4];            /* 0x378 */
    char p388[8];
    f32 f390;               /* 0x390 */
    f32 f394;               /* 0x394 */
    s32 f398;               /* 0x398 */
    s32 f39C;               /* 0x39C */
    s32 f3A0;               /* 0x3A0 */
    char p3A4[4];
    s32 f3A8;               /* 0x3A8 */
    s32 f3AC;               /* 0x3AC */
    char name[0x40];        /* 0x3B0 */
    f32 time;               /* 0x3F0 */
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
    s32 f3FC;               /* 0x3FC */
    s32 f400;               /* 0x400 */
} Shift;

extern char D_003B8830[];
extern struct { s32 n; } D_003F736C;
extern struct { s32 n; } D_003F8A10;
extern char D_003D9938[];
extern char D_003D9950[];
extern char D_003D9960[];
extern Shift *Effect_construct(Shift *, void *);
extern void FUN_0038e360(char *, char *, s32 *);
extern void FUN_001d2bd0(void *, s32);
extern void *lump_get_entry(s32, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001f62b0(void *, u32);
extern void debug_print(s32, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void *EffectPlayerRegenerate_type(void);

typedef struct Item { char p0[0x34]; f32 f34; } Item;
static inline Item *find_item(void *a)
{
    char *o = VC(char *, a, 0x150);
    VE *e = VENT(o, 0x20);
    char *t = o + e->d;

    return ((Item *(*)(void *, void *))e->f)(t, EffectPlayerRegenerate_type());
}

Shift *Power_EffectShapeShift_construct(Shift *self, Actor *owner, s32 a2, s32 a3, f32 time, f32 k)
{
    s32 zero;
    u32 i;

    Effect_construct(self, owner);
    self->vt = D_003B8830;
    self->owner = owner;
    self->start = D_003F736C.n;
    self->end = D_003F736C.n + (s32)time;
    self->f378[0] = 0;
    self->f378[1] = 0;
    self->f378[2] = 0;
    self->f378[3] = 0;
    self->f3A8 = a2;
    self->f3AC = a3;
    self->time = time;
    self->f3F8 = 0;
    self->f3FC = 0;
    self->f400 = 0;
    zero = 0;
    FUN_0038e360(self->name, self->name + 0x3F, &zero);
    FUN_001d2bd0(self->owner->f6F8, 1);
    self->f398 = 0;
    self->f3A0 = VC(s32, VC(void *, self->owner, 0x138), 0x10);
    self->f39C = VC(s32, VC(void *, self->owner, 0x138), 0x20);
    self->anim[0].a = self->owner->anim[0].a;
    self->anim[0].b = self->owner->anim[0].b;
    for (i = 1; i < 107; i++) {
        self->anim[i].a = self->owner->anim[i].a;
        self->anim[i].b = self->owner->anim[i].b;
    }
    self->f3F4 = self->owner->f3F4;
    self->owner->f3F4 = 1;
    self->f394 = VC(f32, self->owner, 0x38);
    self->f390 = VC(f32, self->owner, 0x28);
    if ((f32)(D_003F736C.n - D_003F8A10.n) < 30.0f) {
        self->f3FC = 1;
    } else {
        void *res;

        FUN_001a43f8(lump_get_entry(self->owner->anim[0].a, D_003D9938, 1), self->owner, 1.0f);
        FUN_001f62b0(self->owner->glow, 0x21C4394A);
        res = lump_get_entry(self->owner->anim[0].a, D_003D9950, 1);
        if (res && !self->owner->f3DC) {
            debug_print(0x40, D_003D9960, D_003F736C.n);
            FUN_00106a88(0.1f, self->owner->mix, res, 4);
        }
        VC1(void, VC(void *, owner, 0x150), 0x70, f32, k);
        find_item(owner)->f34 = 0.0f;
    }
    return self;
}
