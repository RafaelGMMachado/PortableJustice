#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Line {
    u16 *title;
    u16 *text;
    f32 h;
    struct Line *next;
} Line;
typedef struct Scroll {
    Line *head;
    f32 y;
    f32 total;
    f32 gap;
    f32 lineH;
    f32 titleH;
    f32 titleH2;
    s32 x;
    s32 width;
    s32 margin;
    s32 bottom;
    s32 p2C;
    s32 shadow;
    s32 noClip;
    s32 active;
    s32 paused;
    s32 clipX, clipW, clipTop, clipBottom;
    u32 colorText, colorTitle;
    void *font;
} Scroll;

extern void *D_003F7580;
extern void *D_003F7584;
extern s32 FUN_00148758(u16 *);
extern u16 *FUN_00148788(u16 *, u16);
extern void text_batch_begin(void *, s32, u32, s32);
extern void FUN_0014d788(u32, s32, s32);
extern void text_set_clip(s32, s32, s32, s32);
extern void text_batch_end(void);
extern void FUN_0014f0b0(s32, s32, u16 *, s32);
extern s32 FUN_0014f120(s32, s32, u16 *, s32, s32, s32, s32);

static inline s32 iround(f32 x) { return x >= 0.0f ? x + 0.5f : x - 0.5f; }
static inline void clip(Scroll *s) { text_set_clip(s->clipX, s->clipTop, s->clipW, s->clipBottom); }
/* sombra preta e depois o texto na cor pedida */
static inline s32 draw_text(Scroll *s, f32 y, u16 *str, u32 color)
{
    FUN_0014d788(0x80000000, -1, 0);
    FUN_0014f120(s->x + s->shadow, iround(y + (f32)s->shadow), str, s->width, -100, s->bottom, (s32)s->lineH);
    FUN_0014d788(color, -1, 0);
    return FUN_0014f120(s->x, iround(y), str, s->width, -100, s->bottom, (s32)s->lineH);
}

void FUN_00118980(Scroll *self)
{
    Line *e, *l;
    f32 y;
    s32 len;

    if (self->paused || !self->active)
        return;
    if (self->y + self->head->h + (f32)self->margin > (f32)self->clipTop) {
        len = FUN_00148758(self->head->title);
        if (self->noClip) {
            text_batch_begin(D_003F7580, 5, self->colorTitle, -1);
        } else {
            text_batch_begin(D_003F7584, 5, self->colorTitle, -1);
            clip(self);
        }
        FUN_0014d788(0x80000000, -1, 0);
        FUN_0014f0b0(self->x + self->shadow, iround(self->y + (f32)self->shadow), self->head->title, len);
        FUN_0014d788(self->colorTitle, -1, 0);
        FUN_0014f0b0(self->x, iround(self->y), self->head->title, len);
        text_batch_end();
    }
    self->total = self->noClip ? self->titleH2 : self->titleH;
    l = self->head->next;
    y = self->y + self->total;
    if (self->y + l->h + (f32)self->margin > (f32)self->clipTop) {
        len = FUN_00148758(l->title);
        text_batch_begin(D_003F7584, 5, self->colorTitle, -1);
        if (!self->noClip)
            clip(self);
        FUN_0014d788(0x80000000, -1, 0);
        FUN_0014f0b0(self->x + self->shadow, iround(y + (f32)self->shadow), l->title, len);
        FUN_0014d788(self->colorTitle, -1, 0);
        FUN_0014f0b0(self->x, iround(y), l->title, len);
        text_batch_end();
    }
    self->total += self->titleH;
    y += self->titleH;
    e = l->next;
    for (l = e; e; e = e->next) {
        if (e->h > 0.0f && (y - e->h - (f32)self->margin > (f32)self->clipBottom || y + e->h + (f32)self->margin < (f32)self->clipTop)) {
            self->total += e->h;
            y += e->h;
            if (e->title) {
                if (e == l) {
                    f32 g = self->gap * 0.5f;

                    self->total += g;
                    y += g;
                } else if (e->next && e->next->title) {
                    self->total += self->gap;
                    y += self->gap;
                }
            } else if (e->text) {
                self->total += self->gap;
                y += self->gap;
            }
        } else {
            u16 *str, *nl;
            u32 color;

            e->h = 0.0f;
            if (e->title) {
                color = self->colorTitle;
                text_batch_begin(e == l ? D_003F7584 : self->font, 5, self->colorTitle, -1);
                str = e->title;
            } else {
                color = self->colorText;
                text_batch_begin(self->font, 5, color, -1);
                str = e->text;
            }
            if (!self->noClip)
                clip(self);
            nl = FUN_00148788(str, '\n');
            if (nl) {
                u16 *s = str;

                while (s) {
                    f32 h;

                    if (nl)
                        *nl = 0;
                    h = draw_text(self, y, s, color);
                    self->total += h;
                    y += h;
                    e->h += h;
                    if (!nl)
                        break;
                    *nl = '\n';
                    s = nl + 1;
                    if (!s)
                        break;
                    nl = FUN_00148788(s, '\n');
                }
            } else {
                f32 h = draw_text(self, y, str, color);

                self->total += h;
                y += h;
                e->h = h;
            }
            text_batch_end();
            if (e->title) {
                if (e == l) {
                    f32 g = self->gap * 0.5f;

                    self->total += g;
                    y += g;
                } else if (e->next && e->next->title) {
                    self->total += self->gap;
                    y += self->gap;
                }
            } else if (e->text) {
                self->total += self->gap;
                y += self->gap;
            }
        }
    }
}
