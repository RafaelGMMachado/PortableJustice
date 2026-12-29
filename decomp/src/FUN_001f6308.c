#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFC)(void *, u32);
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Ref {
    char pad[0xC];
    void *obj;              /* 0x0C */
} Ref;

typedef struct Fade {
    Ref *ref;               /* 0x00 */
    u32 color;              /* 0x04 */
    s32 min;                /* 0x08 */
    s32 max;                /* 0x0C */
    f32 step;               /* 0x10 */
    s32 loop;               /* 0x14 */
    s32 f18;                /* 0x18 */
    s32 mode;               /* 0x1C */
    f32 value;              /* 0x20 */
    s32 up;                 /* 0x24 */
    s32 f28;
    s32 done;               /* 0x2C */
} Fade;

extern s32 game_is_paused(void);
extern void *handle_target(void *h);

static inline s32 handle_valid(Ref **h)
{
    Ref *r = *h;
    s32 v = 0;

    if (r)
        v = r->obj != 0;
    return v;
}

static inline void *get_sub(void *o)
{
    VE *e = VENT(o, 0x138);
    return e->f((char *)o + e->d);
}

static inline void set_color(void *s, u32 color)
{
    VE *e = VENT(s, 0x68);
    ((PFC)e->f)((char *)s + e->d, color);
}

/* cor remontada por componentes, como o construtor Cor(r, g, b, a) do C++ (CODEGEN_MAP C299) */
static inline u32 cor_pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 cor_alfa(u32 c, u32 a) { return cor_pack(c, c >> 8, c >> 16, a); }

s32 Power_GlowOscillator_v2(Fade *f)
{
    u32 color;
    s32 a;

    if (f->done)
        return 0;
    color = f->color;
    if (!game_is_paused()) {
        if (f->up)
            f->value += f->step;
        else
            f->value -= f->step;
        if (f->value < f->min) {
            f->value = f->min;
            f->up = 1;
            if (!f->loop)
                return 0;
            if (f->mode == 2 && f->f18 == 1)
                return 0;
        }
        if (f->max < f->value) {
            f->value = f->max;
            f->up = 0;
            if (f->mode == 2 && f->f18 == 0)
                return 0;
        }
    }
    a = (s32)f->value;
    if (handle_valid(&f->ref)) {
        color = cor_alfa(color, a);
        set_color(get_sub(handle_target(f)), color);
    }
    return 1;
}
