#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mgr { char *vt; } Mgr;
typedef struct Screen {
    char pad000[0x518];
    /* 0x518 */ f32 alpha;
    char pad51C[0x244];
    /* 0x760 */ s32 tinted;
    /* 0x764 */ u32 color;
} Screen;
typedef struct Self {
    char pad000[0x30C];
    /* 0x30C */ Screen *screen;
    /* 0x310 */ s16 cur;
    /* 0x312 */ s16 from;
    /* 0x314 */ s16 to;
} Self;

extern Mgr *D_003F81D0;
extern char D_003F9858[];
extern char D_003F9868[];
extern char D_003E49B8[];

#ifdef __mips__
extern void *FUN_001488f8(void *tmp, f32 v, char *name, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
#else
extern void *FUN_001488f8(void *tmp, f32 v, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, char *name);
#endif
extern void string_manager_create(void);
extern Screen *FUN_0016c368(char *name, char *kind, s32 v);
extern void FUN_0016ba78(Screen *o, f32 v);

static inline Mgr *mgr(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline void mgr_set(Mgr *m, s32 i, char *text)
{
    VE *e = (VE *)(m->vt + 0x30);

    ((void (*)(void *, s32, char *))e->f)((char *)m + e->d, i, text);
}

void FUN_00296a88(Self *self, s16 from, s16 to)
{
    char tmp[0x40];

    self->from = from;
    self->cur = 0;
    self->to = to;
#ifdef __mips__
    FUN_001488f8(tmp, self->from, D_003F9858, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
    FUN_001488f8(tmp, self->from, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9858);
#endif
    mgr_set(mgr(), 0, tmp);
#ifdef __mips__
    FUN_001488f8(tmp, self->to, D_003F9858, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
    FUN_001488f8(tmp, self->to, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9858);
#endif
    mgr_set(mgr(), 1, tmp);
    self->screen = FUN_0016c368(D_003F9868, D_003E49B8, 0x14);
    FUN_0016ba78(self->screen, -1.0f);
    self->screen->tinted = 1;
    self->screen->color = ((s32)self->screen->alpha << 24) | 0x408080;
}
