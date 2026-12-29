/* FUN_002eb4c8: atualização por quadro de um ator com máquina de 12 estados e indicador na tela (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vtbl;
} Obj;

typedef struct {
    char pad000[0x518];
    f32 f518;
    char pad51C[0x760 - 0x51C];
    s32 f760;
    s32 f764;
} Hud;

typedef struct Self {
    char pad000[0x48C];
    s32 state;            /* 0x48C */
    s32 f490;             /* 0x490 */
    s32 f494;             /* 0x494 */
    V3 pos;               /* 0x498 */
    V3 target;            /* 0x4A4 */
    f32 radius;           /* 0x4B0 */
    char pad4B4[0x4D0 - 0x4B4];
    s32 f4D0;             /* 0x4D0 */
    char pad4D4[0x4EC - 0x4D4];
    Hud *hud;             /* 0x4EC */
    char pad4F0[0x514 - 0x4F0];
    s32 f514;             /* 0x514 */
    char pad518[0x54C - 0x518];
    s32 f54C;             /* 0x54C */
    s32 f550;             /* 0x550 */
} Self;

typedef struct {
    Self *owner;
    f32 scale;
    V3 offset;
    s16 h14;
    s32 i18;
} Info;

typedef void (*TextFn)(void *, s32, char *);

extern Obj *D_003F81D0;
extern s32 D_003F736C;
typedef struct {
    s32 n;
} Counter;
extern Counter D_003FABCC;
extern char D_003F9BD8[];
extern char D_003F9BE0[];
extern char D_003E8870[];
extern char D_003E87F0[];

extern void FUN_00258758(Self *self, Info *info);
#ifdef __mips__
extern void FUN_001488f8(char *dst, char *fmt, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h);
#else
extern void FUN_001488f8(char *dst, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, char *fmt);
#endif
extern void string_manager_create(void);
extern Hud *FUN_0016c368(char *a, char *b, s32 c);
extern void FUN_0016ba78(Hud *hud, f32 v);
extern f32 FUN_00142c98(s32 a);
extern f32 FUN_00142d50(s32 a);
extern void FUN_002cae10(Self *self, char *name);
extern void FUN_002caaf0(Self *self, s32 a);
extern void FUN_002f0098(Self *self);
extern void FUN_002f1408(Self *self);
extern void FUN_002f15c0(Self *self);
extern void FUN_002f1860(Self *self);
extern void FUN_002f1a10(Self *self);
extern void FUN_002f24d0(Self *self);
extern void FUN_002f1b80(Self *self);
extern void FUN_002f0150(Self *self);
extern void FUN_002eb9e8(Self *self);
extern void FUN_002f0c08(Self *self);
extern void FUN_002eb8d0(Self *self);
extern void FUN_002f2618(Self *self);
extern void FUN_002ef740(Self *self);
extern void FUN_002edaa8(Self *self);
extern void FUN_002ed7a0(Self *self);
extern void FUN_002ec5b0(Self *self);
extern void FUN_002ecee8(Self *self);

static inline void v3_init(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) {
    v3_init(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    V3 *p = a;
    v3_init(r, a->x + b->x, p->y + b->y, p->z + b->z);
}

static inline void info_init(Info *i, Self *owner) {
    i->owner = owner;
    i->scale = 1.0f;
    v3_init(&i->offset, 0.0f, 0.0f, 0.0f);
    i->h14 = 0;
    i->i18 = 0;
}

static inline Obj *text_mgr(void) {
    if (!D_003F81D0)
        string_manager_create();
    return D_003F81D0;
}

static inline void text_set(s32 slot, char *text) {
    Obj *m = text_mgr();
    ((TextFn)m->vtbl[6].f)((char *)m + m->vtbl[6].d, slot, text);
}

void boss_KillerFrost_v23(Self *self)
{
    Info info;
    union {
        char text[0x10];
        V3 dir;
    } u;

    info_init(&info, self);
    FUN_00258758(self, &info);
    self->f490++;
    self->f494++;
    self->f4D0++;
    self->f514++;
    if (!self->hud) {
#ifdef __mips__
        FUN_001488f8(u.text, D_003F9BD8, (f32)self->f54C, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
        FUN_001488f8(u.text, (f32)self->f54C, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9BD8);
#endif
        text_set(0, u.text);
#ifdef __mips__
        FUN_001488f8(u.text, D_003F9BD8, (f32)self->f550, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
#else
        FUN_001488f8(u.text, (f32)self->f550, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9BD8);
#endif
        text_set(1, u.text);
        self->hud = FUN_0016c368(D_003F9BE0, D_003E8870, 0x14);
        FUN_0016ba78(self->hud, -1.0f);
        self->hud->f760 = 1;
        {
            Hud *h = self->hud;
            h->f764 = ((s32)h->f518 << 24) | 0x408080;
        }
    }
    {
        f32 c = FUN_00142c98(D_003F736C * 125);
        f32 s = FUN_00142d50(D_003F736C * 125);
        V3 sum;
        V3 off;
        V3 unused; /* reserva o slot sp+0x40: o original tem 16 bytes sem uso no quadro */
        V3 *p;

        v3_init(&u.dir, c, s, 0.0f);
        v3_scale(&off, &u.dir, self->radius);
        v3_add(&sum, &self->pos, &off);
        self->target = sum;
    }
    if (D_003FABCC.n <= 0) {
        if (self->state) {
            FUN_002cae10(self, D_003E87F0);
            FUN_002caaf0(self, -1);
            self->state = 0;
            self->f490 = 0;
        }
    } else {
        switch (self->state) {
        case 0:
            FUN_002f0098(self);
            break;
        case 1:
            FUN_002f1408(self);
            break;
        case 2:
            FUN_002f15c0(self);
            break;
        case 3:
            FUN_002f1860(self);
            break;
        case 4:
            FUN_002f1a10(self);
            break;
        case 5:
            FUN_002f24d0(self);
            break;
        case 7:
            FUN_002f1b80(self);
            break;
        case 6:
            FUN_002f0150(self);
            break;
        case 8:
            FUN_002eb9e8(self);
            break;
        case 9:
            FUN_002f0c08(self);
            break;
        case 10:
            FUN_002eb8d0(self);
            break;
        case 11:
            FUN_002f2618(self);
            break;
        }
        FUN_002ef740(self);
        FUN_002edaa8(self);
        FUN_002ed7a0(self);
        FUN_002ec5b0(self);
        FUN_002ecee8(self);
    }
}
