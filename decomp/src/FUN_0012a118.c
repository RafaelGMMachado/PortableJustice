/* Hypothesis: FUN_0012a118(self) draws the current caption/credit line centred on screen, fading it
   out after 240 frames and moving to the next of the 10 lines. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Self {
    char pad0[0x18];
    s16 f18;               /* 0x18 */
    s32 active;            /* 0x1C */
    s32 idx;               /* 0x20 */
    s32 timer;             /* 0x24 */
    char text[10][0x100];  /* 0x28 */
} Self;

extern s32 D_003F7584;
extern s32 FUN_0031c488(void);
extern s32 screen_width(void);
extern s32 lib_strlen(const char *);
extern void text_batch_begin(s32, s32, s32, s32);
extern void text_draw_centered(s32, s32, char *, s32);
extern void text_batch_end(void);

static inline s32 center(s32 x, s32 len)
{
    return x - len / 2;
}

void EffectSpecialText_v1(Self *self)
{
    if (self->active != 0) {
        s32 alpha = 200;
        s32 h;
        s32 x;
        s32 len;
        s32 y;

        if (self->timer >= 240) {
            f32 t = (f32)(self->timer - 240) / 60.0f;

            if (t > 1.0f) {
                t = 1.0f;
                self->timer = 0;
                if (++self->idx >= 10) {
                    self->f18 = 0;
                    self->idx = 0;
                    self->active = 0;
                }
            }
            alpha = (s32)(t * -200.0f + 200.0f);
        }
        h = FUN_0031c488();
        x = screen_width() / 2;
        len = lib_strlen(self->text[self->idx]);
        y = h / 2;
        x = center(x, len);
        text_batch_begin(D_003F7584, 6, (alpha << 24) | 0xC86464, -1);
        text_draw_centered(x, y, self->text[self->idx], len);
        text_batch_end();
        self->timer++;
    }
}
