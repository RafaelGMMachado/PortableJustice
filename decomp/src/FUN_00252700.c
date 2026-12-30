/* FUN_00252700 (irmã: FUN_00203ed0): atualização de um estado de arma: avança o tempo de carga, dispara o som quando a animação de preparo se repete e, no fim, toca o clipe seguinte. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct Clip {
    char p00[4];
    s32 len;                /* 0x04 */
} Clip;

typedef struct Track {
    Clip *clip;             /* 0x00 */
    char p04[0x14];
    f32 time;               /* 0x18 */
    char p1C[4];
} Track;

typedef struct Player {
    char p00[4];
    s8 n;                   /* 0x04 */
    char p05[3];
    Track t[1];             /* 0x08 */
} Player;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p004[0x260 - 4];
    char **bank;            /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char f6F8[4];           /* 0x6F8 */
} Owner;

typedef struct Charge {
    char p00[0x10];
    Owner *o;               /* 0x10 */
    char p14[0x30 - 0x14];
    s32 done;               /* 0x30 */
    s32 anim;               /* 0x34 */
    char p38[0x40 - 0x38];
    s32 snd;                /* 0x40 */
    s32 snd2;               /* 0x44 */
    s32 count;              /* 0x48 */
    void *slots;            /* 0x4C */
    char p50[4];
    f32 limit;              /* 0x54 */
    f32 step;               /* 0x58 */
    f32 time;               /* 0x5C */
} Charge;

typedef void *(*PFP)(void *);

asm(".extern D_003F9128, 4");
asm(".extern D_003F9130, 4");
asm(".extern D_003F913C, 4");
asm(".extern D_003F9140, 4");
extern char *D_003F9128;
extern char *D_003F9130;
extern char *D_003F913C;
extern char *D_003F9140;

extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_002520f0(Charge *, f32);
#ifdef __mips__
extern void FUN_001f4d80(Owner *, f32, s32, f32, s32, f32, s64, s32);
#else
extern void FUN_001f4d80(Owner *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern s32 FUN_0019f428(Charge *, s32);
extern s32 FUN_001d2628(void *);
#ifdef __mips__
extern s32 FUN_001f4ba0(Owner *, f32, char *, char *, s32, s32, void **);
#else
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
#endif
extern s32 FUN_00108660(void *, s32, f32);

static inline VE *v_entry(void *o, s32 off)
{
    return (VE *)(*(char **)o + off);
}

static inline void *o_120(void *o)
{
    VE *e = v_entry(o, 0x120);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline void *m_40(void *o)
{
    VE *e = v_entry(o, 0x40);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline void *m_58(void *o)
{
    VE *e = v_entry(o, 0x58);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 anim_frac(Player *p)
{
    s32 i = p->n - 1;

    return p->t[i].time / (f32)p->t[i].clip->len;
}

void FUN_00252700(Charge *self)
{
    f32 frac;
    void *clip;

    self->time += self->step;
    if (self->limit < self->time)
        self->time = self->limit;
    frac = fmin_s(4.0f, anim_frac(m_58(m_40(o_120(self->o)))));
    if (self->snd == -1 && frac > 0.96666664f) {
        if (++self->count >= 3) {
            self->snd = FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F913C, 1), self->o, 1.0f);
            FUN_001a36b8(self->snd);
        }
    }
    FUN_002520f0(self, frac);
#ifdef __mips__
    FUN_001f4d80(self->o, 0.0f, self->o->f3DC, 48.0f, 1, 0.0f, (s64)-1, 0);
#else
    FUN_001f4d80(self->o, self->o->f3DC, 1, (s64)-1, 0, 0.0f, 48.0f, 0.0f);
#endif
    if (!FUN_0019f428(self, 0) || FUN_001d2628(self->o->f6F8)) {
        clip = 0;
#ifdef __mips__
        FUN_001f4ba0(self->o, 0.1f, D_003F9130, D_003F9128, 0, 0x806, &clip);
#else
        FUN_001f4ba0(self->o, D_003F9130, D_003F9128, 0, 0x806, &clip, 0.1f);
#endif
        self->slots = clip;
        self->anim = FUN_00108660(self->slots, 3, 0.1f);
        if (self->snd == -1)
            FUN_001a4038(self->snd2);
        self->snd2 = -1;
        FUN_001a4038(self->snd);
        self->snd = -1;
        FUN_001a43f8(lump_get_entry(*self->o->bank, D_003F9140, 1), self->o, 1.0f);
        self->done = 1;
    }
}
