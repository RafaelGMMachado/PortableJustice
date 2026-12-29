#include "../include/function_names.h"
#include "../include/common.h"

/* Hipotese: gatilho (item/interruptor) que espera um heroi proximo apertar o botao de acao. */
typedef struct { f32 x, y, z; } V3;

typedef struct { s16 delta; s16 pad; void *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 pad; f32 (*fn)(void *); } VFlt;
typedef struct { s16 delta; s16 pad; s32 (*fn)(void *, s32); } VAnim;

typedef struct { char pad0[0xC]; char *vt; } Anim;

typedef struct {
    char *vt;
    char pad4[0x368 - 4];
    s32 idx;
    char pad36C[0x3DC - 0x36C];
    s32 f3DC;
    char pad3E0[0x72C - 0x3E0];
    Anim *anims[22];
    s32 cur;
    char pad788[0x78C - 0x788];
    s32 f78C;
} Hero;

typedef struct {
    s32 f0;
    char pad4[0x6C - 4];
    Hero *hero;
    s32 f70;
    char pad74[0xB8 - 0x74];
} Slot;
extern Slot D_006C2D60[2];

typedef struct { u64 on : 1; u64 who : 1; u64 n : 4; u64 step : 4; } Flags;

typedef struct {
    char *vt;
    char pad4[0x58 - 4];
    union {
        u64 raw;
        Flags fl;
    } u;
    char pad60[0x94 - 0x60];
    f32 f94;
    char pad98[0xAC - 0x98];
    s16 *fAC;
    char padB0[0xB8 - 0xB0];
    void *fB8;
} Self;

typedef struct { s32 pad; s32 v[14]; } Arr;
static inline Arr *arr(Self *s) { return (Arr *)((char *)s + 0x58); }

typedef struct { char pad0[0xC]; u32 fC; u32 f10; } Pad;

extern Pad *player_pad_input(s32);
extern void FUN_00273558(Self *, s32);
extern void FUN_00273650(Self *, s32);
extern void FUN_00273760(Self *);
extern void *handle_target(void *);
extern void FUN_00181e88(void *);

static inline V3 *pos(void *o) { VPos *e = (VPos *)(*(char **)o + 8); return (V3 *)e->fn((char *)o + e->delta); }
static inline f32 radius(void *o) { VFlt *e = (VFlt *)(*(char **)o + 0x28); return e->fn((char *)o + e->delta); }
static inline s32 play(Anim *a, s32 n) { VAnim *e = (VAnim *)(a->vt + 0x28); return e->fn((char *)a + e->delta, n); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void stop(void **h) { if (*h != 0) FUN_00181e88(handle_target(h)); }
static inline s32 ne(s32 a, s32 b) { return a != b; }
static inline s32 busy(Hero *h)
{
    s32 r = 0;

    if ((ne(h->cur, 8) && h->cur != 0) || h->f3DC != 0)
        r = 1;
    return r;
}

void FUN_00273260(Self *self)
{
    s32 i;
    s32 k;
    V3 d;

    for (i = 0; i < 2; i++) {
        Hero *h = D_006C2D60[i].hero;

        if (D_006C2D60[i].f70 != 0 || busy(h)) {
            FUN_00273650(self, i);
        } else {
            v3_sub(&d, pos(h), pos(self));
            if (d.x * d.x + d.y * d.y < radius(self) * radius(self)) {
                Pad *p = player_pad_input(i);

                if ((p->fC | p->f10) & 0x80) {
                    s32 anim = 0x12;

                    FUN_00273760(self);
                    self->u.fl.step = 0;
                    self->f94 = self->fAC[0];
                    self->u.fl.on = 1;
                    self->u.fl.who = i;
                    if (play(h->anims[h->cur], anim))
                        h->f78C = anim;
                    if (D_006C2D60[h->idx].f0 == 2) {
                        for (k = 1; k < (u32)((s32)(self->u.raw >> 2) & 0xF); k += 2)
                            arr(self)->v[k] = arr(self)->v[k - 1];
                    }
                    FUN_00273650(self, i);
                    FUN_00273650(self, (i + 1) % 2);
                    stop(&self->fB8);
                    return;
                }
                FUN_00273558(self, i);
            } else {
                FUN_00273650(self, i);
            }
        }
    }
}
