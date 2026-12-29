/*: desenha a contagem em texto de um painel que aparece e some aos poucos (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Item {
    u8 ch;
    char pad[3];
} Item;

typedef struct Panel {
    char p0[0x58];
    union {
        s64 flags;              /* bit 0 visivel, 1 lado, 2..5 fim, 6..9 inicio */
        struct {
            char skip[4];
            Item items[13];     /* 0x05C */
        } s;
    } u;
    char p90[0x94 - 0x90];
    f32 width;                  /* 0x094 */
    f32 fade;                   /* 0x098 */
    char p9C[0xAC - 0x9C];
    void *bar;                  /* 0x0AC */
    void *tail;                 /* 0x0B0 */
    void *cell;                 /* 0x0B4 */
} Panel;

#define F_SIDE(p) ((s32)((p)->u.flags >> 1) & 1)
#define F_END(p) ((s32)((p)->u.flags >> 2) & 0xF)
#define F_BEGIN(p) ((s32)((p)->u.flags >> 6) & 0xF)

typedef struct Pos {
    s32 v[2];
} Pos;

#define PX pos.v[F_SIDE(self) ]


extern void *D_003F7584;

extern s32 game_is_paused(void);
extern void *lib_memset(void *p, s32 v, s32 n);
extern s32 FUN_0031c488(void);
extern s32 screen_width(void);
extern s32 lib_strlen(const char *s);
extern void text_batch_begin(void *font, s32 a, u32 color, s32 b);
extern void FUN_0014d788(u32 color, s32 alpha, s32 flag);
extern void text_draw_ascii(s32 x, s32 y, const char *text, s32 n);
extern void text_batch_end(void);
extern void FUN_001b3450(void *img, s32 x, s32 y, s32 mode, u32 color);
extern void FUN_001b3470(void *img, s32 x, s32 y, s32 mode, u32 color, s32 x0, s32 y0, s32 x1, s32 y1,
                         s32 a, s32 b);

static inline s64 vis(Panel *p) { return p->u.flags & 1; }
static inline void put(char *t, u32 k, char c) { t[k] = c; }
static inline char *chp(char *t, u32 k) { return t + k; }
static inline void clr(char *t) { lib_memset(t, 0, 0x10); }
static inline void fill(Panel *self, char *t)
{
    u32 k;
    lib_memset(t, 0, 0x10);
    for (k = F_BEGIN(self); k < F_END(self); k++)
        t[k - F_BEGIN(self)] = self->u.s.items[k].ch;
}
static inline void fill2(Panel *self, char *t)
{
    u32 k;
    clr(t);
    for (k = F_BEGIN(self); k < F_END(self); k++)
        *chp(t, k - F_BEGIN(self)) = self->u.s.items[k].ch;
}
static inline void fill3(Panel *self, char *t)
{
    u32 k = F_BEGIN(self);
    lib_memset(t, 0, 0x10);
    while (k < F_END(self)) { t[k - F_BEGIN(self)] = self->u.s.items[k].ch; k++; }
}
static inline s32 lado(Panel *p, Pos *q) { return q->v[F_SIDE(p)]; }
static inline s32 *ladop(Pos *q, s32 i) { return &q->v[i]; }
/* O original recalcula o endereco de text em cada uso, sem fundir com o do preenchimento; depende do quadro. */
#ifdef __mips__
register char *sp_reg asm("$29");
#define TEXTO(t) (sp_reg + 32)
#else
#define TEXTO(t) (t)
#endif
void ButtonPressMiniGame_v24(Panel *self)
{
    char text[0x10];
    Pos pos;
    Pos tmp;
    s32 y;
    s32 x;
    s32 n;
    s32 i;
    u32 color;
    char *s;
    u32 k;

    if ((self->u.flags & 0x3C) == 0)
        return;
    if (game_is_paused())
        return;
    if (vis(self) || self->fade != 0.0f) {
        if (vis(self))
            self->fade += 0.13333334f;
        else
            self->fade -= 0.13333334f;
    } else
        return;
    if (self->fade > 1.0f)
        self->fade = 1.0f;
    if (self->fade < 0.0f)
        self->fade = 0.0f;
    { u32 k; char *t = TEXTO(text); lib_memset(t, 0, 0x10);
      for (k = F_BEGIN(self); k < F_END(self); k++) { u8 c = self->u.s.items[k].ch; t[k - F_BEGIN(self) ] = c; }

 }
    y = (s32)((f32)FUN_0031c488() * 0.22916667f);
    tmp.v[0] = 50;
    tmp.v[1] = (s32)((f32)screen_width() - 240.0f);
    pos = tmp;
    x = PX; n = lib_strlen(text) - 1;
    text_batch_begin(D_003F7584, 6, 0x80808080, -1);  i = n; 
    
    FUN_0014d788(((s32)(self->fade * 50.0f) << 24) | 0x808080, -1, 0);
    __asm__("" : "=r"(i) : "0"(i)); if (n >= 0) for (;;) {
        s32 ty = y + 0x16;
        s32 cx = x + i * 29 + 4;

        text_draw_ascii(cx, ty, &text[i], 1);
        if (i == 0) {
            FUN_0014d788(((s32)(self->fade * 128.0f) << 24) | 0x808080, -1, 0);
            text_draw_ascii(cx, ty, &text[i], 1);
        }
    if (--i < 0) break; }
    text_batch_end();
    color = ((s32)(self->fade * 128.0f) << 24) | 0x808080;
    for (i = n; i >= 0; i--)
        FUN_001b3450(self->cell, x + i * 29, y, 6, color);
    FUN_001b3470(self->bar, PX, y + 0x1E, 6, color, PX, y + 0x1E,
                 PX + (s32)self->width, y + 0x3C, 0, 0);
    FUN_001b3450(self->tail, PX, y + 0x1E, 6, color);
}
