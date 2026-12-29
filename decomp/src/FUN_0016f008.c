/* Caixa de texto do HUD ancorada por tipo (cantos, centro, rodapé), com ícone opcional à esquerda. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };

typedef struct V2 { f32 x, y; } V2;
typedef struct Margin { s16 w, h; } Margin;
typedef struct Str3 { u16 c[3]; } Str3;

typedef struct Box {
    char p0[4];
    V2 pos;             /* 0x4 */
    char pC[0x102];
    char text[0x406];   /* 0x10E */
    s32 fadeMax;        /* 0x514 */
    f32 fade;           /* 0x518 */
    char p51c[8];
    f32 visible;        /* 0x524 */
    u32 color;          /* 0x528 */
    char p52c[8];
    u32 kind;           /* 0x534 */
    char p538[0x10C];
    V2 rect;            /* 0x644 */
    char *vt;           /* 0x64C */
    char frame[0x28];   /* 0x650 */
    Margin *margin;     /* 0x678 */
    char p67c[0x144];
    s32 icon;           /* 0x7C0 */
    s32 frames;         /* 0x7C4 */
} Box;

#define VE_AT(o, off) ((struct VE *)((o)->vt + (off)))
#define VCALLV(o, off) (((void (*)(void *))VE_AT(o, off)->f)((char *)(o) + VE_AT(o, off)->d))
#define VCALLI(o, off) (((s32 (*)(void *))VE_AT(o, off)->f)((char *)(o) + VE_AT(o, off)->d))

asm(".extern D_003F7AC8, 4");
extern s32 D_003F7580;
extern s32 D_003F7584;
extern s32 D_003F7588;
extern Str3 D_003F7AC0[];
extern s32 D_003F7AC8;
extern struct { f32 v; } D_003F6EE8;

extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern s32 screen_safe_left(void);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c588(void);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern s32 FUN_00167ed0(s32);
extern s32 FUN_00164d40(s32);
extern void *lib_memset(void *, s32, s32);
extern s32 FUN_0014df28(s32, void *, s32);
extern f32 FUN_00386a60(void *);
extern s32 FUN_00386a58(void *);
extern void text_batch_begin(s32, s32, u32, s32);
extern s32 FUN_0014f120(s32, s32, void *, s32, s32, s32, s32);
extern s32 FUN_0014eaa0(s32, s32, void *, s32, s32, s32, s32);
extern void text_batch_end(void);
extern void FUN_0014e6b8(s32, s32, u16 *, s32);
extern s32 FUN_00148c00(u32, f32);
extern void FUN_001b0e00(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *);

static inline void text_begin(Box *self, s32 font)
{
    u32 c = self->color;
    u32 r = c & 0xFF;
    u32 g = (c >> 8) & 0xFF;
    u32 b = (c >> 16) & 0xFF;
    s32 a;

    a = FUN_00386a60(self) / (f32) FUN_00386a58(self) * 128.0f;
    text_batch_begin(font, 6, r | g << 8 | b << 16 | a << 24, -1);
}

void HUDTipMessage_v11(Box *self)
{
    u16 icon[2];
    s32 px;
    s32 py;
    s32 x;
    s32 y;
    s32 maxW;
    s32 xoff = FUN_0019c300(0);
    s32 iconW = 0;
    s32 minW;
    s32 marginH;
    s32 lines = 0;
    s32 pad;
    s32 offY;
    s32 minH = 0;
    s32 bot;
    s32 centerX = 0;
    s32 centerY = 0;
    s32 left = 1;
    s32 font;
    s32 oneLine = 1;
    s32 above = 1;
    s32 iconFont;
    s32 refH;
    char *text;
    s32 total;
    s32 marginW;
    s32 gap;
    s32 w;
    s32 extra;
    s32 h;
    V2 *pos;

    maxW = FUN_0019c300(300);
    minW = FUN_0019c300(150);
    pad = FUN_0019c300(4);
    offY = FUN_0019c328(0x26);
    bot = FUN_0019c328(0xF);
    font = D_003F7588;
    lib_memset(icon, 0, 4);
    if (self->visible == 0.0f)
        return;
    iconFont = D_003F7580;
    self->frames++;
    switch (self->kind) {
    case 0:
        px = screen_safe_left() + FUN_0019c300(-0x18);
        py = FUN_0019c588() - FUN_0019c328(0x1E);
        maxW = FUN_0019c300(0xE1);
        if (FUN_00167ed0(0))
            return;
        break;
    case 1:
        left = 0;
        px = screen_safe_right() - FUN_0019c300(-0x18);
        py = FUN_0019c588() - FUN_0019c328(0x1E);
        maxW = FUN_0019c300(0xE1);
        if (FUN_00167ed0(1))
            return;
        break;
    case 3:
        centerX = 1;
        px = screen_width() * 0.5f;
        py = FUN_0019c588() - FUN_0019c328(0);
        maxW = FUN_0019c300(0x17C);
        break;
    case 4:
        centerX = 1;
        px = screen_width() * 0.5f;
        py = FUN_0019c588() - FUN_0019c328(0x23);
        maxW = FUN_0019c300(0x17C);
        break;
    case 7:
        centerX = 1;
        px = screen_width() * 0.5f;
        py = FUN_0019c588() - FUN_0019c328(0x52);
        maxW = FUN_0019c300(0x15E);
        break;
    case 5:
        centerX = 1;
        px = screen_width() * 0.5f;
        py = FUN_0019c328(0xF5);
        font = D_003F7584;
        break;
    case 6:
        centerX = 1;
        above = 0;
        px = screen_width() * 0.5f;
        py = FUN_0019c328(0xF5) + FUN_0019c328(0x1E);
        maxW = FUN_0019c300(0x164);
        minH = FUN_0019c328(0x28);
        break;
    case 2:
    default:
        centerX = 1;
        centerY = 1;
        px = screen_width() * 0.5f;
        py = FUN_0031c488() * 0.5f;
        break;
    }
    VCALLV(self, 0x60);
    VCALLV(self, 0xB0);
    pos = &self->pos;
    if (pos->x >= 0.0f && pos->y >= 0.0f) {
        px = pos->x;
        py = pos->y;
    }
    x = px;
    y = py;
    if (centerX)
        xoff = FUN_0019c300(0);
    if (VCALLI(self, 0x30) == 5) {
        ((void (*)(void *, s32, s32, s32))VE_AT(self, 0xA8)->f)((char *)self + VE_AT(self, 0xA8)->d, x, y, font);
        return;
    }
    if (self->icon > 0) {
        icon[0] = FUN_00164d40(self->icon);
        iconW = FUN_0014df28(iconFont, icon, 0xF4240);
        iconW += FUN_0019c300(2);
        if (self->kind <= 1)
            oneLine = 0;
        maxW -= iconW;
        minW -= iconW;
    }
    text_begin(self, iconFont);
    {
        Str3 sample = D_003F7AC0[0];

        refH = FUN_0014eaa0(0, 0, &sample, screen_width() << 1, 0, 0, 0x15);
    }
    text_batch_end();
    text_begin(self, font);
    if (D_003F7AC8 == 0)
        D_003F7AC8 = refH * 1.33f;
    if (oneLine)
        lines = FUN_0014f120(0, 0, self->text, maxW, 0, 0, 0x15);
    if (D_003F7AC8 < lines)
        oneLine = 0;
    if (!oneLine)
        lines = FUN_0014eaa0(0, 0, self->text, maxW, 0, 0, 0x15);
    marginW = self->margin->w;
    marginH = self->margin->h;
    if (marginW >= pad)
        gap = 0;
    else
        gap = pad - marginW;
    text = self->text;
    w = FUN_0014df28(font, text, 0xF4240) + 5;
    if (w < minW) {
        s32 d = (minW - w) / 2;

        if (oneLine) {
            xoff += d;
            gap += d;
        } else {
            xoff += d * 2;
        }
    }
    w = maxW < w ? maxW : w;
    total = marginW * 2 + gap + iconW + w + xoff;
    if (!left)
        x = px - total + marginW + gap + iconW;
    else if (centerX)
        x = px - w / 2 + iconW / 2;
    else
        x = px + marginW + gap + iconW;
    if (centerY) {
        offY = 0;
        y = py - bot;
        y -= lines / 2;
    } else if (above) {
        y = py - (lines + marginH);
    }
    if (lines >= minH)
        extra = 0;
    else
        extra = minH - lines;
    y += (s32) (extra * 0.5f);
    if (oneLine) {
        x += w / 2;
        lines = FUN_0014f120(x + pad, y + offY, text, w, -100, FUN_0031c488() << 1, 0x15);
    } else {
        lines = FUN_0014eaa0(x + pad, y + offY, text, w, -100, FUN_0031c488() << 1, 0x15);
    }
    text_batch_end();
    if (iconW > 0) {
        s32 dy;

        if (oneLine)
            x -= w / 2;
        x -= iconW;
        dy = 0;
        if (D_003F7AC8 >= lines)
            dy = FUN_0019c328(3);
        text_begin(self, iconFont);
        FUN_0014e6b8(x + pad, y + offY + lines / 2 - refH / 2 + dy, icon, 0xF4240);
        text_batch_end();
    }
    if (centerY)
        y -= bot / 2 + marginH;
    else
        y -= bot;
    y -= (s32) (extra * 0.5f);
    if (!left)
        x = px - total;
    else if (centerX)
        x = px - total / 2;
    else
        x = px;
    h = FUN_0019c328(0x4B);
    self->rect.x = x;
    self->rect.y = y;
    FUN_001b0e00(x, y, total, lines + extra + h, 6, FUN_00148c00((s32) self->fade << 24 | 0x808080, D_003F6EE8.v), 0, 0, 0,
                 self->frame);
}
