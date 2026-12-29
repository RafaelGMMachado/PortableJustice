/* FUN_002ed7a0: cronometro regressivo do HUD, com o fim de partida quando zera (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x518];
    f32 alpha;          /* 0x518 */
    char pad51C[0x764 - 0x51C];
    s32 color;          /* 0x764 */
} Hud;

typedef struct {
    char pad0[0x4CC];
    s32 rounds;         /* 0x4CC */
    s32 pad4D0;
    s32 f4D4;
    s32 who;            /* 0x4D8 */
    s32 warned;         /* 0x4DC */
    char pad4E0[0x4EC - 0x4E0];
    Hud *hud;           /* 0x4EC */
    char pad4F0[0x4F8 - 0x4F0];
    s32 sudden;         /* 0x4F8 */
    char pad4FC[0x54C - 0x4FC];
    s32 min;            /* 0x54C */
    s32 sec;            /* 0x550 */
    s32 frames;         /* 0x554 */
} Self;

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 pad; void (*fn)(void *, s32, char *); } VText;

asm(".extern D_003FBCE4, 4");
extern struct { s32 v; } D_003FBCE4;
extern Obj *D_003F81D0;
extern char D_003F9BD8[];
extern char D_003F9BE0[];
extern char D_003F9BE8[];
extern char D_003F9BF0[];
extern char D_003F9BF8[];

#ifdef __mips__
extern void FUN_001488f8(char *, char *, f32, f32, f32, f32, f32, f32, f32, f32);
#else
extern void FUN_001488f8(char *, f32, f32, f32, f32, f32, f32, f32, f32, char *);
#endif
extern void FUN_0016b8c8(Hud *, char *);
extern void hud_pause_message_show(char *, char *, s32);
extern void death_task_start(s32);
extern void string_manager_create(void);
extern s32 FUN_002edd20(Self *, s32);
extern void FUN_002f0b60(Self *, s32);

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
#ifdef __mips__
    FUN_001488f8(buf, fmt, v, z, z, z, z, z, z, z);
#else
    FUN_001488f8(buf, v, z, z, z, z, z, z, z, fmt);
#endif
}

void FUN_002ed7a0(Self *self)
{
    char buf[0x40];
    f32 zero;

    if (self->hud != 0 && ++self->frames > 60) {
        self->frames = 0;
        if (D_003FBCE4.v == 0) {
            if (--self->sec < 0) {
                self->sec = 59;
                if (--self->min < 0) {
                    self->min = 0;
                    self->sec = 0;
                    D_003FBCE4.v = 1;
                    if (self->sudden == 0)
                        hud_pause_message_show(D_003F9BF0, D_003F9BF8, 0);
                }
            }
            if (self->min == 0 && self->sec == 4 && self->sudden == 0 && self->f4D4 == 0) {
                self->warned = 1;
                FUN_002f0b60(self, 1);
            }
            zero = 0.0f;
            format(buf, D_003F9BD8, self->min, zero);
            set_text(texts(), 0, buf);
            if (self->sec < 10)
                format(buf, D_003F9BE8, self->sec, zero);
            else
                format(buf, D_003F9BD8, self->sec, zero);
            set_text(texts(), 1, buf);
            FUN_0016b8c8(self->hud, D_003F9BE0);
        }
    }

    if (D_003FBCE4.v != 0) {
        if (self->sudden != 0) {
            if (FUN_002edd20(self, self->who) == 0) {
                s32 last;

                self->min = 1;
                self->sec = 30;
                last = 2;
                if (++self->rounds == last)
                    self->min = 0;
                D_003FBCE4.v = 0;
                self->sudden = 0;
                self->hud->color = ((s32)self->hud->alpha << 24) | 0x408080;
            }
        } else if (!FUN_002edd20(self, 0) || !FUN_002edd20(self, 1) || !FUN_002edd20(self, 2)) {
            self->min = 0;
            self->sec = 0;
            D_003FBCE4.v = 0;
            death_task_start(0);
        }
    }
}
