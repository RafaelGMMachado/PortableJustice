/* FUN_002a38a8: ativa um item/interruptor quando o ator certo chega: efeito, som, mensagem (hipótese). */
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

typedef struct Self {
    VE *vtbl;                 /* 0x00 */
    char pad004[0x98 - 0x4];
    s32 f98;                  /* 0x98 */
    s32 f9C;                  /* 0x9C */
} Self;

typedef struct {
    char pad000[0x368];
    s32 player;               /* 0x368 */
} Actor;

typedef struct {
    char pad000[0x64C];
    VE *vtbl;                 /* 0x64C */
} Widget;

typedef struct {
    u16 id;
    u16 value;
} Pair;

typedef struct {
    char s[16];
} Name;

typedef V3 *(*PosFn)(void *);
typedef void (*TextFn)(void *, s32, char *);
typedef void (*AnimFn)(void *, char *);

extern Obj *D_003F81D0;
extern Name D_003E5630;
extern char D_003F9908[];
extern char D_003E5640[];
extern char D_003F9910[];
extern char D_003F9918[];
extern char D_003F9920[];
extern char D_003E5658[];

extern s64 actor_get_flags(void *);
extern void FUN_00296300(void);
extern void *FUN_0017b380(s32);
extern void dirty_ParticleEffect_construct(void *, V3 *, s32);
extern s32 FUN_001715b0(char *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_001c87a0(s32, s32);
extern s32 FUN_001719b8(Pair *);
extern char *FUN_00171a88(s32);
extern s32 lib_strcmp(const char *, const char *);
extern void FUN_001488f8(char *dst, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, char *fmt);
extern void string_manager_create(void);
extern Widget *FUN_0016df08(char *, s32);
extern void FUN_0016b9f0(Widget *, s32);
extern void FUN_00182110(Self *);

static inline V3 *get_pos(Self *self) {
    return ((PosFn)self->vtbl[1].f)((char *)self + self->vtbl[1].d);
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

void JLH_Collectible_v26(Self *self, s32 unused, Actor *who)
{
    Name name;
    V3 pos;
    Pair list[32];
    char msg[0x40];
    V3 *p;
    s32 value;
    s32 n;
    s32 i;
    Widget *w;

    if (self->f9C || self->f98 || !who)
        return;
    if (!(actor_get_flags(who) & 0x100000))
        return;

    FUN_00296300();
    p = get_pos(self);
    dirty_ParticleEffect_construct(FUN_0017b380(0x68), p, 5);
    name = D_003E5630;
    if (FUN_001715b0(name.s)) {
        void *snd = lump_get_entry(D_003F9908, D_003E5640, 1);
        pos = *get_pos(self);
        FUN_001a4640(snd, &pos, 1.0f);
    } else {
        FUN_001c87a0(who->player, 0xC);
    }

    value = 0;
    n = FUN_001719b8(list);
    for (i = 0; i < n; i++) {
        if (lib_strcmp(FUN_00171a88(list[i].id), D_003E5630.s) == 0) {
            value = list[i].value;
            break;
        }
    }

    FUN_001488f8(msg, (f32)value, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F9910);
    text_set(0, msg);

    {
        s32 p = who->player;
        if (value == 1)
            w = FUN_0016df08(D_003F9918, p == 1 ? 2 : 1);
        else
            w = FUN_0016df08(D_003F9920, p == 1 ? 2 : 1);
    }
    if (w) {
        FUN_0016b9f0(w, 0xF);
        FUN_0016b9f0(w, 0x1E);
        ((AnimFn)w->vtbl[19].f)((char *)w + w->vtbl[19].d, D_003E5658);
    }
    self->f9C = 1;
    FUN_00182110(self);
}
