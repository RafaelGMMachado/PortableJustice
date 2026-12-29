/* FUN_0030fe78: atualizacao por quadro de um objeto com estados: ativa, interpola um valor
 * ao longo de 180 quadros e periodicamente volta ao repouso. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9E00, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *p; } Handle;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Target {
    char pad0[0x60];
    s32 f60;
    s32 f64;
    s32 f68;
} Target;

typedef struct Self {
    VEnt *vt;       /* 0x00 */
    char pad4[0x54];
    s32 f58;
    s32 f5C;
    Handle target;  /* 0x60 */
    char pad64[0x30];
    s32 frame;      /* 0x94 */
    s32 pad98;
    f32 from;       /* 0x9C */
    f32 step;       /* 0xA0 */
    f32 to;         /* 0xA4 */
    s32 fA8;
    s32 fAC;
    char padB0[8];
    s32 fB8;
    s32 fBC;
    char padC0[0x318];
    s32 sound;      /* 0x3D8 */
    void *snd_name; /* 0x3DC */
} Self;

extern void *D_003FABF8;
extern s32 D_003F9E00;
extern Handle D_003FBB98;
extern char D_003EB150[];
extern char D_003EB200[];
extern char D_003EB238[];
extern char D_003EB248[];
extern char D_003EB258[];

extern s32 FUN_0010ec48(void *);
extern void *lump_get_entry(void *, void *, s32);
extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void *handle_target(Handle *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_003101d8(Self *);

#define VSLOT(o, n) (&((o)->vt)[n])
#define VTHIS(o, n) ((char *)(o) + VSLOT(o, n)->delta)

static inline Obj *vget(Obj *o, s32 n) {
    return ((Obj *(*)(void *))VSLOT(o, n)->fn)(VTHIS(o, n));
}

static inline V3 *vpos(Self *o) {
    return ((V3 *(*)(void *))VSLOT(o, 1)->fn)(VTHIS(o, 1));
}

static inline void *model(Self *self) {
    return vget(vget(vget((Obj *)self, 36), 8), 11);
}

void FUN_0030fe78(Self *self) {
    V3 pos;

    switch (FUN_0010ec48(D_003FABF8)) {
    case 1:
        goto run;
    case -1:
        self->fAC = 1;
    run:
        if (self->fA8 != 0) {
            void *anim = lump_get_entry(D_003EB150, D_003EB238, 1);
            Target *t;

            FUN_00188fd0(self, actor_get_flags(self) & ~0x200ULL);
            FUN_00106a88(0.1f, model(self), anim, 6);
            self->fA8 = 0;
            self->step = (self->to - self->from) / 180.0f;
            t = handle_target(&self->target);
            t->f64 = 0;
            t->f68 = 1;
            t->f60 = 0;
            self->fB8 = 0;
            self->fBC = 0;
            self->frame = 0;
            return;
        }
        if (self->f58 == 0) {
            ((void (*)(void *, f32))VSLOT(self, 6)->fn)(VTHIS(self, 6),
                                                       self->from + self->step * (f32)self->frame);
            if (self->frame == 180) {
                void *anim = lump_get_entry(D_003EB150, D_003EB248, 1);

                if (self->sound == -1) {
                    pos = *vpos(self);
                    self->sound = FUN_001a4640(self->snd_name, &pos, 1.0f);
                    FUN_001a36b8(self->sound);
                }
                FUN_00106a88(0.1f, model(self), anim, 1);
                self->f58 = 1;
                self->f5C = 1;
                D_003F9E00 = 0;
                return;
            }
        } else if (D_003F9E00 % 180 == 0 &&
                   (D_003F9E00 >= 500 || (actor_get_flags(handle_target(&D_003FBB98)) & 0x800000))) {
            FUN_003101d8(self);
            self->f58 = 0;
            if (self->sound != -1) {
                void *snd;

                FUN_001a4038(self->sound);
                self->sound = -1;
                snd = lump_get_entry(D_003EB200, D_003EB258, 1);
                pos = *vpos(self);
                FUN_001a4640(snd, &pos, 1.0f);
            }
            D_003F9E00 = 0;
            return;
        }
        break;
    default:
        if (self->f58 == 0) {
            self->fB8 = 1;
            self->fBC = 1;
        }
        break;
    }
    if (self->f5C != 0) {
        D_003F9E00++;
    }
}
