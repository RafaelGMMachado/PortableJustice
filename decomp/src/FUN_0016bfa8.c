/* FUN_0016bfa8: desenha um item do HUD (icone, barra, texto e contagem) (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct VtEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *self);
} VtEntry;

typedef struct Self {
    char p0[4];
    V2 pos;                     /* 0x004 */
    char p0C[0x10E - 0xC];
    char name[0x518 - 0x10E];   /* 0x10E */
    f32 alpha;                  /* 0x518 */
    char p51C[0x524 - 0x51C];
    f32 visible;                /* 0x524 */
    u32 color;                  /* 0x528 */
    char p52C[0x644 - 0x52C];
    V2 last;                    /* 0x644 */
    VtEntry *vtable;            /* 0x64C */
    s32 count;                  /* 0x650 */
    char p654[0x758 - 0x654];
    void *icon;                 /* 0x758 */
    s16 *frame;                 /* 0x75C */
    s32 isText;                 /* 0x760 */
    u16 tintLo;                 /* 0x764 */
    u8 tintHi;                  /* 0x766 */
    char p767[0x7A8 - 0x767];
    void *badge;                /* 0x7A8 */
    s32 hasBadge;               /* 0x7AC */
    f32 badgeArg;               /* 0x7B0 */
} Self;

extern void *D_003F7588;
extern char D_003F7AA8[];

extern s32 screen_width(void);
extern s32 FUN_0019c4d0(void);
extern s32 FUN_0019c300(s32 v);
extern s32 FUN_0019c328(s32 v);
extern void FUN_001afa90(void *img, f32 x, f32 y, f32 angle, f32 scale, f32 size, s32 mode, u32 color);
extern f32 FUN_00386a60(Self *self);
extern s32 FUN_00386a58(Self *self);
extern void text_batch_begin(void *font, s32 a, u32 color, s32 b);
extern void FUN_0014eaa0(s32 x, s32 y, const char *text, s32 a, s32 b, s32 c, s32 d);
extern void FUN_0014d788(u32 color, s32 alpha, s32 flag);
extern void FUN_0014f0b0(s32 x, s32 y, const char *text, s32 width);
extern void lib_sprintf(char *out, const char *fmt, ...);
extern void text_draw_centered(s32 x, s32 y, const char *text, s32 width);
extern void text_batch_end(void);
extern void FUN_001b3450(void *img, s32 x, s32 y, s32 mode, u32 color);

static inline u32 rgba(u32 r, u32 g, u32 b, u32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

void HUDCounterMessage_v11(Self *self)
{
    char buf[0x20];
    V2 *pos;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    u32 c;

    if (self->visible == 0.0f)
        return;
    if (self->icon == 0)
        return;
    self->vtable[12].fn((char *)self + self->vtable[12].delta);
    pos = &self->pos;
    if (self->pos.x >= 0.0f && pos->y >= 0.0f) {
        x = (s32)self->pos.x;
        y = (s32)pos->y;
    } else {
        x = (screen_width() >> 1) - ((*self->frame + 0x50) >> 1);
        y = FUN_0019c4d0();
    }
    dx = FUN_0019c300(0x3E);
    dy = FUN_0019c328(0x2E);
    if (self->hasBadge != 0) {
        f32 bx = (f32)x + (f32)FUN_0019c300(0x1E);
        s32 by = FUN_0019c328(0x1E);

        FUN_001afa90(self->badge, bx, (f32)y + (f32)by, self->badgeArg, 1.0f, 50.0f, 7, ((s32)self->alpha << 24) | 0x808080);
    }
    c = self->color;
    text_batch_begin(D_003F7588, 6,
                 rgba(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF,
                      (s32)(FUN_00386a60(self) / (f32)FUN_00386a58(self) * 128.0f)),
                 -1);
    if (self->isText == 0)
        FUN_0014eaa0(x + dx, y + dy, self->name, 0x72, -100, 500, 14);
    FUN_0014d788(self->tintLo | (self->tintHi << 16) | ((s32)self->alpha << 24), (s32)self->alpha, 0);
    dx = FUN_0019c300(0x41);
    dy = FUN_0019c328(0x15);
    if (self->isText != 0) {
        FUN_0014f0b0(x + dx, y + dy, self->name, 1000000);
    } else if (self->count >= 0) {
        lib_sprintf(buf, D_003F7AA8, self->count);
        text_draw_centered(x + dx, y + dy, buf, 10000);
    }
    text_batch_end();
    dx = FUN_0019c300(7);
    dy = FUN_0019c328(7);
    FUN_001b3450(self->frame, x + dx, y + dy, 6, ((s32)self->alpha << 24) | 0x808080);
    FUN_001b3450(self->icon, x, y, 6, ((s32)self->alpha << 24) | 0x808080);
    self->last.x = x;
    self->last.y = y;
}
