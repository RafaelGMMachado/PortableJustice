/* FUN_0016e140: desenha o rotulo de texto de um objeto, com icone opcional.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Self {
    char p0[4];
    struct V2 { f32 x, y; } pos; /* 0x004 */
    char pC[0x102];
    u16 text[1];            /* 0x10E */
    char p110[0x408];
    f32 f518;
    char p51c[8];
    f32 f524;
    u32 color;              /* 0x528 */
    char p52c[4];
    s32 f530;
    u32 mode;               /* 0x534 */
    char p538[0x10C];
    f32 lastX;              /* 0x644 */
    f32 lastY;              /* 0x648 */
    char *vt;               /* 0x64C */
    s16 *icon;              /* 0x650 */
    char p654[0x104];
    s32 glyph;              /* 0x758 */
    char p75c[0x108];
    s32 f864;
} Self;

extern void *D_003F7588;
__asm__(".extern D_003F7588, 16");

extern s32 FUN_0019c328(s32);
extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c1c8(s32);
extern s32 screen_safe_left(void);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c4d0(void);
extern s32 FUN_0019c588(void);
extern s32 screen_width(void);
extern void lib_memset(void *, s32, s32);
extern f32 FUN_00386a60(Self *);
extern s32 FUN_00386a58(Self *);
extern void text_batch_begin(void *, s32, s32, s32);
extern u16 FUN_00164d40(s32);
extern s32 FUN_0014df28(void *, u16 *, s32);
extern void FUN_0014eaa0(s32, s32, u16 *, s32, s32, s32, s32);
extern void FUN_0014f0b0(s32, s32, u16 *, s32);
extern void FUN_0014e6b8(s32, s32, u16 *, s32);
extern Self *FUN_0016e070(Self *, u32);
extern void text_batch_end(void);
extern void FUN_001b3450(s16 *, s32, s32, s32, u32);

typedef struct V2 V2;
static inline s32 inside(V2 *p) { return p->x >= 0.0f && p->y >= 0.0f; }


static inline void vcall(Self *self, s32 off)
{
    VE *e = (VE *)(self->vt + off);

    ((void (*)(void *))e->f)((char *)self + e->d);
}

static inline u32 rgba(u32 r, u32 g, u32 b, u32 a)
{
    return b | (g << 8) | (r << 16) | (a << 24);
}

void HUDBriefMessage_v11(Self *self)
{
    vcall(self, 0x60);
    vcall(self, 0xA8);
    if (self->f524 != 0.0f) {
        u16 buf[2];
        s32 twoLines, iconW, shadow;
        V2 *p ;
        s32 size = 0xDC;
        s32 center = 1;
        s32 lineH;
        s32 gap;
        s32 px, py;
        s32 x;
        s32 w;
        s32 top;

        lineH = FUN_0019c328(0x12);
        gap = FUN_0019c300(0);
        twoLines = 0;
        shadow = FUN_0019c328(-4);
        iconW = 0;
        lib_memset(buf, 0, 4);
        {
            u32 c = *(volatile u32 *)&self->color;
            u32 b = c & 0xFF;
            u32 g = (c >> 8) & 0xFF;
            u32 r = (c >> 16) & 0xFF;
            f32 alpha = FUN_00386a60(self);

            text_batch_begin(D_003F7588, 6,
                         rgba(r, g, b, (s32)(alpha / (f32)FUN_00386a58(self) * 128.0f)), -1);
        }
        if (self->glyph > 0) {
            buf[0] = FUN_00164d40(self->glyph);
            iconW = FUN_0014df28(D_003F7588, buf, 0xF4240) + gap;
            FUN_0014eaa0(0, 0, buf, 0x280, 0, 0, 0x15);
        } else if (self->icon) {
            iconW = *self->icon + gap;
        }
        if ((p = &self->pos, self->pos.x >= 0.0f) && p->y >= 0.0f) {
            px = p->x; py = p->y;
        } else {
            switch (self->mode) {
            case 5:
                center = 0;
                px = screen_safe_left() + FUN_0019c300(0x4B);
                py = FUN_0019c4d0() + FUN_0019c328(0x29);
                break;
            case 6:
                center = 0;
                px = screen_safe_right() - FUN_0019c300(0x91);
                twoLines = 0;
                py = FUN_0019c4d0() + FUN_0019c328(0x29);
                break;
            case 3:
                px = screen_width() >> 1;
                py = FUN_0019c4d0();
                {
                    s32 n = self->f530;

                    py -= n * FUN_0019c328(0x15);
                }
                break;
            case 1:
                center = 0;
                px = screen_safe_left() + FUN_0019c300(0x46);
                py = FUN_0019c4d0() + FUN_0019c328(0x3C);
                {
                    s32 n = self->f530;

                    py -= n * FUN_0019c328(0x15);
                }
                break;
            case 2:
                center = 0;
                px = screen_safe_right() - FUN_0019c300(0x4E);
                twoLines = 1;
                py = FUN_0019c4d0() + FUN_0019c328(0x3C);
                {
                    s32 n = self->f530;

                    py -= n * FUN_0019c328(0x15);
                }
                break;
            case 0:
                size = 0xFA;
                px = FUN_0019c1a0(0x140);
                py = FUN_0019c588() - FUN_0019c328(0x4B);
                {
                    s32 n = self->f530;

                    py -= n * FUN_0019c328(0x15);
                }
                break;
            default:
                size = 0x258;
                px = FUN_0019c1a0(0x140);
                py = FUN_0019c1c8(0xF0);
                break;
            }
        }
        FUN_0019c1a0(size);
        x = px;
        w = FUN_0014df28(D_003F7588, self->text, 0xF4240);
        top = py;
        if (center) {
            FUN_0014f0b0(x - FUN_0019c300(0), top + lineH - 2, self->text, 0xF4240);
            x -= w / 2;
        } else if (!twoLines) {
            x += iconW - FUN_0019c300(8);
            FUN_0014e6b8(x, top + lineH - 2, self->text, 0xF4240);
        } else {
            Self *other;

            x += FUN_0019c300(8);
            other = FUN_0016e070(self, self->mode);
            if (other && other != self) {
                x = other->f864;
            } else {
                s32 last = self->f864;

                x -= w;
                if (last >= 0) {
                    s32 end = last + w + FUN_0019c300(8);
                    s32 lim = screen_safe_right();

                    if (end < lim - FUN_0019c300(0x46))
                        x = self->f864;
                }
            }
            {
                s32 lim = screen_safe_right();

                if (lim - FUN_0019c300(0x91) < x) {
                    x = screen_safe_right() - FUN_0019c300(0x91);
                }
            }
            self->f864 = x;
            FUN_0014e6b8(x, top + lineH - 2, self->text, 0xF4240);
        }
        if (buf[0]) {
            s32 bx = x - iconW + FUN_0019c300(3);

            FUN_0014e6b8(bx, py + lineH + FUN_0019c328(-2), buf, 0xF4240);
        }
        text_batch_end();
        if (buf[0]) {
            self->lastY = py;
            self->lastX = x - iconW;
        } else {
            x -= iconW;
            top = py + shadow;
            if (self->icon)
                FUN_001b3450(self->icon, x, top, 6, ((s32)self->f518 << 24) | 0x808080);
            self->lastX = x;
            self->lastY = top;
        }
    }
}
