/* Caixa de dialogo do HUD (hipotese): texto quebrado em linhas e uma fileira de botoes; alarga ou sobe
 * a caixa ate caber acima do limite da tela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };

typedef struct V2 { f32 x, y; } V2;

typedef struct Btn {
    char key[4];        /* 0x00 */
    u16 text[0x20];     /* 0x04 */
    s32 keyX;           /* 0x44 */
    s32 textX;          /* 0x48 */
    char p4c[0x44];
    s32 kind;           /* 0x90 */
    char p94[4];
} Btn;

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
    char p52c[0x118];
    f32 rectX;          /* 0x644 */
    f32 rectY;          /* 0x648 */
    char *vt;           /* 0x64C */
    char p650[0x102];
    char title[0x402];  /* 0x752 */
    char extra[0x64];   /* 0xB54 */
    Btn btn[3];         /* 0xBB8 */
    u16 titleColor;     /* 0xD80 */
    u8 titleColorHi;    /* 0xD82 */
    char pD83[0x61];
    s32 nbtn;           /* 0xDE4 */
} Box;

#define VE_AT(o, off) ((struct VE *)((o)->vt + (off)))
#define VCALLV(o, off) (((void (*)(void *))VE_AT(o, off)->f)((char *)(o) + VE_AT(o, off)->d))
#define VCALLI(o, off) (((s32 (*)(void *))VE_AT(o, off)->f)((char *)(o) + VE_AT(o, off)->d))

extern s16 D_003FAD52;
extern s32 D_003F7964;
extern s32 D_003F7AE0;
extern char D_003F79D0[];
extern f32 D_003F6EE8;

extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c1c8(s32);
extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern s32 screen_safe_left(void);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c588(void);
extern s32 FUN_0016d0b8(s32);
extern s32 FUN_0014d500(s32, char *, s32);
extern s32 FUN_00148758(u16 *);
extern s32 FUN_0014df28(s32, u16 *, s32);
extern f32 FUN_00386a60(void *);
extern s32 FUN_00386a58(void *);
extern void text_batch_begin(s32, s32, u32, s32);
extern s32 FUN_0014f120(s32, s32, char *, s32, s32, s32, s32);
extern s32 FUN_0014eaa0(s32, s32, char *, s32, s32, s32, s32);
extern s32 card_command(s32, s32, s32);
extern s32 FUN_0031c488(void);
extern Box *FUN_00171408(s32, char *, s32);
extern void text_batch_end(void);
extern void FUN_0014f0b0(s32, s32, char *, s32);
extern void text_draw_ascii(s32, s32, char *, s32);
extern void FUN_0014e6b8(s32, s32, u16 *, s32);
extern s32 FUN_00148c00(u32, f32);
extern void FUN_001b0e00(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *);

static inline char *btn_key(Btn *b)
{
    return (char *) b;
}

static inline void body_color(Box *self, s32 font)
{
    u32 c = self->color;
    u32 r = c & 0xFF;
    u32 g = (c >> 8) & 0xFF;
    u32 b = (c >> 16) & 0xFF;
    s32 a;

    a = FUN_00386a60(self) / (f32) FUN_00386a58(self) * 128.0f;
    text_batch_begin(font, 7, r | g << 8 | b << 16 | a << 24, -1);
}

void HUDPauseMessage_v11(Box *self)
{
    s32 cx;
    s32 px;
    s32 py;
    s32 pad;
    s32 titleFont;
    s32 bodyFont;
    s32 keyFont;
    s32 space;
    s32 w;
    s32 h;
    s32 total;
    s32 gap;
    s32 maxW;
    s32 lines;
    s32 limit;
    s32 i;
    s32 used;
    V2 *pos;
    s32 set;

    w = FUN_0019c1a0(0x15E);
    pad = FUN_0019c328(0xE);
    titleFont = FUN_0016d0b8(1);
    bodyFont = FUN_0016d0b8(0);
    keyFont = FUN_0016d0b8(1);
    if (self->visible == 0.0f)
        return;
    VCALLV(self, 0x60);
    VCALLV(self, 0xA8);
    pos = &self->pos;
    if (pos->x >= 0.0f && pos->y >= 0.0f) {
        px = pos->x;
        py = pos->y;
    } else {
        px = FUN_0019c1a0(0x140);
        if (VCALLI(self, 0x30) == 2)
            py = FUN_0019c328(0x6E);
        else
            py = FUN_0019c1c8(0x96);
    }
    cx = px;
    used = FUN_0019c328(0x1E);
    h = py + pad;
    h += used;
    cx -= w / 2;
    if (VCALLI(self, 0x30) == 2)
        h += FUN_0019c328(8);
    total = 0;
    space = FUN_0019c300(4);
    gap = FUN_0019c300(0x19);
    maxW = screen_safe_right() - screen_safe_left() - 10;
    for (i = 0; i < self->nbtn; i++) {
        total += (i > 0) * gap;
        self->btn[i].keyX = total;
        if (self->btn[i].kind == 0) {
            total += FUN_0014d500(keyFont, btn_key(&self->btn[i]), 1);
            total += space;
        }
        if (self->btn[i].text[0] != 0) {
            self->btn[i].textX = total;
            total += FUN_0014df28(bodyFont, self->btn[i].text, FUN_00148758(self->btn[i].text));
        }
    }
    if (w < total) {
        s32 d = total - w + 0x28;

        if (maxW < w + d)
            d = maxW - w;
        w += d;
        cx -= d / 2;
    }
    body_color(self, bodyFont);
    {
        s32 tx = cx + FUN_0019c1a0(8) + w / 2;

        lines = FUN_0014f120(tx, h + FUN_0019c1c8(0), self->text, w - 4, 0x270F, -1, 0x15);
    }
    used = card_command(0x14, 0, 0) != 0;
    limit = FUN_0019c588();
    if (D_003FAD52 != 0 || used)
        limit = D_003F7964 - 10;
    {
        Box *other = FUN_00171408(D_003F7AE0, D_003F79D0, 7);

        if (other != 0 && other->rectY < (f32) limit)
            limit = other->rectY;
    }
    i = 0;
    while (i++ < 200 && h + FUN_0019c1c8(0) + lines >= limit) {
        if ((i & 1) && w < maxW) {
            w += 0x14;
            cx -= 10;
            if (cx < screen_safe_left()) {
                w -= (screen_safe_left() - cx) * 2;
                cx = screen_safe_left();
            }
        } else if (h >= 0x79 || w >= maxW) {
            h -= 5;
            py -= 5;
        }
        {
            s32 tx = cx + FUN_0019c1a0(8);

            lines = FUN_0014eaa0(tx, h + FUN_0019c1c8(0), self->text, w - 4, 0x270F, -1, 0x15);
        }
    }
    if (h < 0) {
        py = 0;
        h = 0;
    }
    if (lines >= 0x1F) {
        s32 tx = cx + FUN_0019c1a0(8);
        s32 ty = h + FUN_0019c1c8(0);

        lines = FUN_0014eaa0(tx, ty, self->text, w - 4, -1, FUN_0031c488() << 1, 0x15);
    } else {
        s32 tx = cx + FUN_0019c1a0(8) + w / 2;
        s32 ty = h + FUN_0019c1c8(0);

        lines = FUN_0014f120(tx, ty, self->text, w - 4, -1, FUN_0031c488() << 1, 0x15);
    }
    text_batch_end();
    {
        s32 a = self->fade / (f32) self->fadeMax * 128.0f;

        text_batch_begin(titleFont, 7, self->titleColor | self->titleColorHi << 16 | a << 24, -1);
    }
    {
        s32 off = FUN_0019c328(2);

        FUN_0014f0b0(px, py + pad + off, self->title, 0xF4240);
    }
    text_batch_end();
    {
        s32 x0 = px - total / 2;

        set = 0;
        for (i = 0; i < self->nbtn; i++) {
            if (self->btn[i].kind != 1) {
                s32 x;

                if (!set) {
                    s32 a = self->fade / (f32) self->fadeMax * 127.0f;

                    text_batch_begin(keyFont, 7, a << 24 | 0x7F7F7F, -1);
                    set = 1;
                }
                x = x0 + self->btn[i].keyX;
                text_draw_ascii(x, h + lines + FUN_0019c328(8), btn_key(&self->btn[i]), 1);
            }
        }
        if (set)
            text_batch_end();
    }
    if (self->btn[0].text[0] != 0) {
        s32 x0;
        s32 j;

        set = 0;
        x0 = px - total / 2;

        for (j = 0; j < self->nbtn; j++) {
            if (self->btn[j].text[0] != 0) {
                s32 x;

                if (!set) {
                    set = 1;
                    body_color(self, bodyFont);
                }
                x = x0 + self->btn[j].textX;
                FUN_0014e6b8(x, h + lines + FUN_0019c328(8), self->btn[j].text, 0xF4240);
            }
        }
        if (set)
            text_batch_end();
    }
    h -= FUN_0019c328(0x1E);
    h -= pad;
    if (VCALLI(self, 0x30) == 2)
        h -= FUN_0019c328(8);
    {
        s32 rx;
        s32 ry;
        s32 extraH;
        s32 rw;

        rx = cx - 4;
        ry = h - 6;
        extraH = FUN_0019c328(0x46);
        self->rectX = rx;
        self->rectY = ry;
        rw = w + FUN_0019c1a0(8);
        FUN_001b0e00(rx, ry, rw, lines + extraH, 7,
                     FUN_00148c00((s32) self->fade << 24 | 0x808080, D_003F6EE8), 0, 0, 0, self->extra);
    }
}
