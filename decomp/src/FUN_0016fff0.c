/* FUN_0016fff0: desenha um cronometro do HUD (rotulo, minutos:segundos e nome) (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct VtEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *self);
} VtEntry;

typedef struct TxtEntry {
    s16 delta;
    s16 index;
    void (*fn)(void);
} TxtEntry;

typedef struct Txt {
    TxtEntry *vt;
} Txt;

typedef char *(*TxtFind)(void *self, const char *key, s32 flag);
typedef void (*TxtSet)(void *self, s32 slot, char *text);

typedef struct Self {
    char p0[4];
    V2 pos;                     /* 0x004 */
    s8 showName;                /* 0x00C */
    char p0D[0x10E - 0xD];
    char name[0x514 - 0x10E];   /* 0x10E */
    s32 alphaMax;               /* 0x514 */
    f32 alpha;                  /* 0x518 */
    char p51C[0x524 - 0x51C];
    f32 visible;                /* 0x524 */
    u32 color;                  /* 0x528 */
    char p52C[0x644 - 0x52C];
    V2 last;                    /* 0x644 */
    VtEntry *vtable;            /* 0x64C */
    char p650[0x654 - 0x650];
    f32 time;                   /* 0x654 */
    s32 total;                  /* 0x658 */
    u16 tintLo;                 /* 0x65C */
    u8 tintHi;                  /* 0x65E */
    char p65F[0x664 - 0x65F];
    s32 countdown;              /* 0x664 */
} Self;

extern void *D_003F7588;
extern void *D_003F7AE0;
extern Txt *D_003F81D0;
extern char D_003CF2B0[];
extern char D_003F7AA8[];
extern char D_003F7AD0[];
extern char D_003F7AD8[];

extern s32 screen_width(void);
extern s32 FUN_0019c4d0(void);
extern s32 FUN_0019c300(s32 v);
extern s32 FUN_0019c328(s32 v);
extern void *FUN_001712d8(void *table, char *name);
extern void text_batch_begin(void *font, s32 a, u32 color, s32 b);
#ifdef __mips__
extern void FUN_001488f8(char *out, f32 v, char *fmt, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
#else
extern void FUN_001488f8(char *out, f32 v, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, char *fmt);
#endif
extern void string_manager_create(void);
extern f32 FUN_00386a60(Self *self);
extern s32 FUN_00386a58(Self *self);
extern void FUN_0014d788(u32 color, s32 alpha, s32 flag);
extern void FUN_0014f0b0(s32 x, s32 y, const char *text, s32 width);
extern void text_batch_end(void);

static inline u32 rgba(u32 r, u32 g, u32 b, u32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

static inline Txt *txt(void)
{
    if (!D_003F81D0)
        string_manager_create();
    return D_003F81D0;
}

static inline void txt_set(Txt *t, s32 slot, char *text)
{
    TxtEntry *e = &t->vt[6];

    ((TxtSet)e->fn)((char *)t + e->delta, slot, text);
}

static inline char *txt_find(Txt *t, const char *key, s32 flag)
{
    TxtEntry *e = &t->vt[3];

    return ((TxtFind)e->fn)((char *)t + e->delta, key, flag);
}

void HUDTimerMessage_v11(Self *self)
{
    char buf[0x40];
    void *font = D_003F7588;
    V2 *pos;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 secs;
    s32 t;
    u32 c;

    if (self->visible == 0.0f)
        return;
    self->vtable[12].fn((char *)self + self->vtable[12].delta);
    pos = &self->pos;
    if (self->pos.x >= 0.0f && pos->y >= 0.0f) {
        x = (s32)self->pos.x;
        y = (s32)pos->y;
    } else {
        x = screen_width() >> 1;
        y = FUN_0019c4d0();
        x += FUN_0019c300(0xA);
        if (!FUN_001712d8(D_003F7AE0, D_003CF2B0))
            y += FUN_0019c328(0x12);
        else
            y += FUN_0019c328(0x4B);
    }
    text_batch_begin(font, 6,
                 self->tintLo | (self->tintHi << 16) | ((s32)(self->alpha / (f32)self->alphaMax * 128.0f) << 24),
                 -1);
    t = !self->countdown ? (s32)self->time : self->total - (s32)self->time;
    secs = t % 60;
#ifdef __mips__
    FUN_001488f8(buf, t / 60, D_003F7AA8, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
    FUN_001488f8(buf, t / 60, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F7AA8);
#endif
    txt_set(txt(), 0, buf);
    if (secs < 10) {
#ifdef __mips__
        FUN_001488f8(buf, secs, D_003F7AD0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
        FUN_001488f8(buf, secs, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F7AD0);
#endif
    } else {
#ifdef __mips__
        FUN_001488f8(buf, secs, D_003F7AA8, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
        FUN_001488f8(buf, secs, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F7AA8);
#endif
    }
    txt_set(txt(), 1, buf);
    FUN_0014f0b0(x, y, txt_find(txt(), D_003F7AD8, 0), 1000000);
    if (self->showName) {
        c = self->color;
        FUN_0014d788(rgba(c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF,
                          (s32)(FUN_00386a60(self) / (f32)FUN_00386a58(self) * 128.0f)),
                     (s32)self->alpha, 0);
        dx = FUN_0019c300(0);
        dy = FUN_0019c328(0x11);
        FUN_0014f0b0(x + dx, y + dy, self->name, 1000000);
    }
    text_batch_end();
    self->last.x = x;
    self->last.y = y;
}
