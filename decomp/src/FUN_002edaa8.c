#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad0[0x4F8];
    s32 active;         /* 0x4F8 */
    char pad4FC[0x20];
    V3 point0;          /* 0x51C */
    V3 point1;          /* 0x528 */
    V3 point2;          /* 0x534 */
    V3 dir;             /* 0x540 */
} Self;

extern s32 D_003F9C00;
extern char D_003E8790[];
extern char *D_003F9BD0;
extern struct { s32 value; } D_003FAC0C;
asm(".extern D_003F9C00, 4");
asm(".extern D_003F9BD0, 4");

extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *d, const V3 *a, f32 s)
{
    v3_set(d, a->x * s, a->y * s, a->z * s);
}

static inline void streak(V3 *p, f32 width, f32 length)
{
    face_sprite_add(p, width, length, 0xC8, 0x32, 0x32, 0x32, D_003FAC0C.value, 0, 6);
}

static inline void streaks(V3 *a, V3 *b, V3 *c)
{
    f32 width = 10.0f;
    f32 length = 15000.0f;

    streak(a, width, length);
    streak(b, width, length);
    streak(c, width, length);
}

static inline void play(void *snd, V3 pos)
{
    FUN_001a4640(snd, &pos, 1.0f);
}

static inline void pulse(Self *self, s32 period)
{
    s32 i;

    D_003F9C00++;
    if (D_003F9C00 >= period) {
        if (self->active && D_003F9C00 == period) {
            play(lump_get_entry(D_003E8790, D_003F9BD0, 1), self->point1);
        }
        {
            V3 a = self->point0;
            V3 b = self->point1;
            V3 c = self->point2;

            for (i = 0; i < 6; i++) {
                V3 step;

                streaks(&a, &b, &c);
                v3_scale(&step, &self->dir, 7.0f);
                v3_add(&a, &a, &step);
                v3_scale(&step, &self->dir, 7.0f);
                v3_add(&b, &b, &step);
                v3_scale(&step, &self->dir, 7.0f);
                v3_add(&c, &c, &step);
            }
        }
    }
    if (D_003F9C00 > period * 2)
        D_003F9C00 = 0;
}

/* Efeito periódico: som e três rastros. Nomes são hipóteses. */
void FUN_002edaa8(Self *self)
{
    pulse(self, 0x18);
}
