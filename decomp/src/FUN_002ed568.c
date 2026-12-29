/* Começa a morte súbita: efeito, aviso e cronômetro em 0:05 (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct {
    char pad0[0x518];
    f32 alpha;          /* 0x518 */
    char pad51C[0x764 - 0x51C];
    s32 color;          /* 0x764 */
} Hud;

typedef struct {
    char pad0[0x4D8];
    s32 who;            /* 0x4D8 */
    s32 warned;         /* 0x4DC */
    char pad4E0[0x4EC - 0x4E0];
    Hud *hud;           /* 0x4EC */
    char pad4F0[0x4F8 - 0x4F0];
    s32 sudden;         /* 0x4F8 */
    char pad4FC[0x534 - 0x4FC];
    V3 center;          /* 0x534 */
    char pad540[0x54C - 0x540];
    s32 min;            /* 0x54C */
    s32 sec;            /* 0x550 */
    s32 frames;         /* 0x554 */
} Self;

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 pad; void (*fn)(void *, s32, char *); } VText;

asm(".extern D_003F9BCC, 4");
extern char *D_003F9BCC;
extern Obj *D_003F81D0;
extern char D_003E8790[];
extern char D_003E8930[];
extern char D_003E8940[];
extern char D_003F9BD8[];
extern char D_003F9BE0[];
extern char D_003F9BE8[];

extern void FUN_001488f8(char *, f32, f32, f32, f32, f32, f32, f32, f32, char *);
extern void FUN_0016b8c8(Hud *, char *);
extern void hud_pause_message_show(char *, char *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void string_manager_create(void);
extern void FUN_002f2620(Self *);

static inline Obj *texts(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline void set_text(Obj *o, s32 id, char *s)
{
    VText *e = (VText *)(o->vt + 0x30);

    e->fn((char *)o + e->delta, id, s);
}

static inline void format(char *buf, char *fmt, f32 v, f32 z)
{
    FUN_001488f8(buf, v, z, z, z, z, z, z, z, fmt);
}

void FUN_002ed568(Self *self, s32 who)
{
    V3 p;
    char buf[0x40];
    void *fx;
    char *b;
    f32 zero;
    s32 sudden = self->sudden;

    if (sudden != 0)
        return;
    self->who = who;
    FUN_002f2620(self);
    fx = lump_get_entry(D_003E8790, D_003F9BCC, 1);
    p = self->center;
    FUN_001a4640(fx, &p, 1.0f);
    hud_pause_message_show(D_003E8930, D_003E8940, 0);
    self->sec = 5;
    self->sudden = 1;
    self->min = 0;
    self->frames = 0;
    self->warned = 0;
    if (self->hud != 0) {
        zero = sudden;
        b = buf;
        format(b, D_003F9BD8, self->min, zero);
        set_text(texts(), 0, b);
        if (self->sec < 10)
            format(b, D_003F9BE8, self->sec, zero);
        else
            format(b, D_003F9BD8, self->sec, zero);
        set_text(texts(), 1, b);
        FUN_0016b8c8(self->hud, D_003F9BE0);
        self->hud->color = ((s32)self->hud->alpha << 24) | 0x2020FF;
    }
}
