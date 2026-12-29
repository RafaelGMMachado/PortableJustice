/* Barra de vida do HUD (hipotese): razao atual/maximo por chamadas virtuais, duas barras que deslizam
 * ate o alvo, fade do nome e tres retangulos.
 * D_003F7960 como uniao: o store precisa poder ser alias da leitura dos campos f32. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Img { s16 w; s16 h; } Img;
typedef struct H { void *p; } H;
struct VE { s16 d; s16 i; void *f; };
typedef struct Actor { void *vt; char p4[0x28]; s32 f2C; } Actor;

typedef struct Bar {
    char p0[0x44];
    f32 front;          /* 0x44 */
    f32 back;           /* 0x48 */
    s32 target;         /* 0x4C */
    s32 diff;           /* 0x50 */
    f32 stepA;          /* 0x54 */
    f32 stepB;          /* 0x58 */
    f32 stepC;          /* 0x5C */
    s32 alpha;          /* 0x60 */
    char p64[8];
    s32 timer;          /* 0x6C */
    char p70[8];
    s32 full;           /* 0x78 */
} Bar;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)(*(char **)o_ + (off)); ((T)e_->f)(o_ + e_->d); })

extern void *D_003FBB98;
asm(".extern D_003FABF8, 4");
extern void *D_003FABF8;
asm(".extern D_003F7900, 4");
extern Img *D_003F7900;
asm(".extern D_003F7904, 4");
extern Img *D_003F7904;
asm(".extern D_003F7908, 4");
extern Img *D_003F7908;
asm(".extern D_003F7960, 4");
extern union U7960 { s32 i; f32 f; } D_003F7960;
extern s32 D_003F7584;
extern char D_006CB7D0[];

extern Actor *handle_target(void **);
extern s64 actor_get_flags(void *);
extern s32 FUN_0010a648(void *);
extern s32 FUN_0019c588(void);
extern s32 screen_width(void);
extern void *FUN_001aea70(s32);
extern void FUN_00148630(char *, void *);
extern void lib_sprintf(char *, s32);
extern void text_batch_begin(s32, s32, u32, s32);
extern void text_draw_centered(s32, s32, char *, s32);
extern void text_batch_end(void);
extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern void FUN_001b3470(Img *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32);

static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

static inline s32 iabs(s32 v)
{
    return v < 0 ? -v : v;
}

void FUN_0016a580(Bar *self)
{
    f32 ratio;
    s32 y;
    s32 x;
    s32 left;
    s32 y1;
    s32 x1;
    f32 fw;
    s32 target;
    s32 ia;
    s32 ib;
    s32 n = 30;
    void *name;

    if (D_003FBB98 == 0)
        return;
    if (actor_get_flags(handle_target(&D_003FBB98)) & 0x80)
        return;
    if (FUN_0010a648(D_003FABF8) != 1)
        return;

    ratio = EE_DIV(VCALL(PFF, VCALL(PFP, handle_target(&D_003FBB98), 0x148), 0x58),
                   VCALL(PFF, VCALL(PFP, handle_target(&D_003FBB98), 0x148), 0x48));
    if (self->full == 0)
        ratio = 1.0f;
    y = FUN_0019c588() - 0x37;
    left = screen_width() / 2 - D_003F7904->w / 2;
    y1 = y + (s32) (D_003F7904->h * 2.0f);
    x = left - 7;
    fw = D_003F7904->w;
    target = x + EE_INT(ratio * fw);
    x1 = left + D_003F7900->w;
    D_003F7960.i = y;
    if (self->front == -1.0f) {
        self->target = x;
        self->back = self->front = x;
    }
    if (self->target != target) {
        s32 d = iabs(target - (s32) self->front);
        f32 a;
        f32 b;
        f32 c;

        self->diff = d;
        a = d < 100 ? 30.0f : 120.0f;
        b = d < 100 ? 20.0f : 100.0f;
        c = d < 100 ? 10.0f : 80.0f;
        self->target = target;
        self->stepA = d / a;
        self->stepB = d / b;
        self->stepC = d / c;
        self->stepA = d / a;
        self->stepC = d / c;
    }
    if (self->front > target)
        self->front -= self->stepA;
    else if (self->front < target)
        self->front += self->stepB;
    if (self->back > target)
        self->back -= self->stepC;
    else if (self->back < target)
        self->back += self->stepA;
    ia = self->front;
    ib = self->back;
    if (iabs(ia - target) < 3)
        self->front = target;
    if (iabs(ib - target) < 3)
        self->back = target;
    if (self->full == 0) {
        if (x + (s32) fw <= self->back)
            self->full = 1;
    }
    if (x >= ib && ratio <= 0.0f) {
        if (self->timer > 0) {
            self->timer--;
            self->alpha = lerp(128.0f, 0.0f, 1.0f - self->timer / 30.0f);
        }
    } else {
        if (self->timer < n) {
            self->alpha = lerp(0.0f, 128.0f, (f32) self->timer / (f32) n);
            self->timer++;
        }
    }
    if (D_006CB7D0[0] == 0) {
        name = FUN_001aea70(handle_target(&D_003FBB98)->f2C);
        if (name == 0)
            lib_sprintf(D_006CB7D0, handle_target(&D_003FBB98)->f2C);
        else
            FUN_00148630(D_006CB7D0, name);
    }
    text_batch_begin(D_003F7584, 6, (self->alpha << 24) | 0x808080, -1);
    {
        s32 tx = x + D_003F7900->w / 2;

        text_draw_centered(tx, y + FUN_0019c328(0x1B), D_006CB7D0, 0x2710);
    }
    text_batch_end();
    {
        s32 ox = FUN_0019c300(8);
        s32 oy = FUN_0019c328(9);
        s32 bx = x + ox;
        s32 by = y + oy;
        s32 by1 = y1 + oy;
        u32 col = (self->alpha << 24) | 0xFFFFFF;
        u32 frame = (self->alpha << 24) | 0xD2D2D2;

        FUN_001b3470(D_003F7904, bx, by, 6, col, bx, by, ib + ox, by1, 0, 0);
        FUN_001b3470(D_003F7908, bx, by, 6, col, bx, by, ia + ox, by1, 0, 0);
        FUN_001b3470(D_003F7900, x, y, 6, frame, x, y, x1, y1, 0, 0);
    }
}
