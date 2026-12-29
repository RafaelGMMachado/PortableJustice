/* HUD de duas barras de vida com nome (hipotese): uma para o alvo em D_003FAD40 e outra para o de
 * D_003FAD48. Irma da FUN_0016a580. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Img { s16 w; s16 h; } Img;
struct VE { s16 d; s16 i; void *f; };

typedef struct Hud {
    s16 life0;          /* 0x00 */
    s16 life1;          /* 0x02 */
    char name0[0x20];   /* 0x04 */
    char name1[0x40];   /* 0x24 */
    s32 alpha0;         /* 0x64 */
    s32 alpha1;         /* 0x68 */
} Hud;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern void *D_003FBB98;
extern void *D_003FAD40;
extern void *D_003FAD48;
extern s32 D_003FABF4;
extern s32 D_003F7588;
extern void *D_006C2E84[];
asm(".extern D_003F790C, 4");
extern Img *D_003F790C;
asm(".extern D_003F7910, 4");
extern Img *D_003F7910;
asm(".extern D_003F7914, 4");
extern Img *D_003F7914;
asm(".extern D_003F7918, 4");
extern Img *D_003F7918;

extern void *handle_target(void **);
extern s64 actor_get_flags(void *);
extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern s32 screen_safe_left(void);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c588(void);
extern s32 screen_width(void);
extern s32 lib_strlen(char *);
extern s32 FUN_0014d500(s32, char *, s32);
extern void text_batch_begin(s32, s32, u32, s32);
extern s32 FUN_0014f820(void);
extern void text_draw_ascii(s32, s32, char *, s32);
extern void text_batch_end(void);
extern void FUN_001b3470(Img *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32);

static inline void label(s32 x, s32 y, s32 off, char *name)
{
    s32 len = lib_strlen(name);
    s32 tw = FUN_0014d500(D_003F7588, name, len);
    s32 cx = D_003F7910->w / 2 + off;
    s32 tx = x + cx - tw / 2;
    s32 th = (s32) ((f32) FUN_0014f820() * 1.5f) + 5;

    text_draw_ascii(tx, y + th, name, 0x186A0);
}

static inline void icon(Img *img, s32 x, s32 y, s32 by, s32 dx, s32 dy, u32 color)
{
    s32 r = img->w + dx;
    s32 b = img->h + dy;

    FUN_001b3470(img, x + dx, y + dy, 6, color, x + dx, y + dy, x + r, by + b, 0, 0);
}

static inline s32 over(s16 v, s32 max)
{
    return v > max;
}

static inline void cap(s16 *v, s32 max)
{
    if (*v > max)
        *v = max;
}

void FUN_0016abf0(Hud *self)
{
    f32 ratio;
    f32 fw;
    f32 fh;
    s32 y;
    s32 x1;
    s32 y1;
    s32 max = 15;

    if (D_003FBB98 != 0)
        return;
    ratio = 0.0f;
    y = FUN_0019c588() - FUN_0019c328(0x32);
    fw = D_003F7910->w;
    fh = D_003F7910->h;
    if (D_003FAD40 != 0) {
        ratio = EE_DIV(VCALL(PFF, VCALL(PFP, handle_target(&D_003FAD40), 0x148), 0x58),
                       VCALL(PFF, VCALL(PFP, handle_target(&D_003FAD40), 0x148), 0x48));
    }
    if (D_003FABF4 == 1) {
        s32 n = self->alpha1;

        if (n > 0) {
            if (self->life1 > self->life0) {
                self->alpha0 = n;
                self->life0 = self->life1;
                self->alpha1 = 0;
                self->life1 = 0;
            }
        }
    }
    if (self->alpha0 > 0 && D_003F7914 != 0) {
        u32 color;
        s32 x;
        s32 left;

        if (D_003FABF4 == 1) {
            left = screen_width() / 2;
            x = left - D_003F790C->w / 2;
        } else {
            left = screen_safe_left();
            x = left + FUN_0019c300(0xA);
        }
        x1 = x + EE_INT(ratio * fw);
        y1 = y + (s32) fh;
        color = (self->alpha0 << 24) | 0x808080;
        if (ratio <= 0.0f)
            cap(&self->life0, 15);
        text_batch_begin(D_003F7588, 6, color, -1);
        label(x, y, 0x22, self->name0);
        text_batch_end();
        icon(D_003F7914, x, y, y1, 4, 3, color);
        FUN_001b3470(D_003F7910, x + 0x22, y + 5, 6, color, x + 0x22, y + 5, x1 + 0x22, y1 + 5, 0, 0);
        FUN_001b3470(D_003F790C, x, y, 6, color, x, y, x + D_003F790C->w, y + D_003F790C->h, 0, 0);
    }
    if (D_003FAD48 != 0) {
        ratio = EE_DIV(VCALL(PFF, VCALL(PFP, handle_target(&D_003FAD48), 0x148), 0x58),
                       VCALL(PFF, VCALL(PFP, handle_target(&D_003FAD48), 0x148), 0x48));
    } else {
        ratio = 0.0f;
    }
    if (self->alpha1 > 0 && D_003F7918 != 0) {
        u32 color;
        s32 x;

        x = screen_safe_right() - FUN_0019c300(D_003F790C->w);
        y1 = y + (s32) fh;
        x1 = EE_INT(ratio * fw);
        color = (self->alpha1 << 24) | 0x808080;
        if ((ratio <= 0.0f && over(self->life1, 15)) || (over(self->life1, 15) && (actor_get_flags(D_006C2E84[0]) & 0x800000)))
            self->life1 = 15;
        text_batch_begin(D_003F7588, 6, color, -1);
        label(x, y, 3, self->name1);
        text_batch_end();
        icon(D_003F7918, x, y, y1, 0xDB, 4, color);
        {
            s32 r = x1 + 3;

            FUN_001b3470(D_003F7910, x + 3, y + 5, 6, color, x + 3, y + 5, x + r, y1 + 5, 0, 0);
        }
        FUN_001b3470(D_003F790C, x, y, 6, color, x, y, x + D_003F790C->w, y + D_003F790C->h, 1, 0);
    }
}
