/* FUN_001d4b08: botao de acao do heroi: conforme o tipo do alvo e o botao apertado, escolhe
 * animacao, golpe ou o proximo estado (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct VObj {
    VE *vtable;
} VObj;

typedef struct State {
    char p0[0xC];
    VE *vtable;                 /* 0x0C */
} State;

typedef struct Handle {
    void *obj;
    void *next;
} Handle;

typedef struct Slot {
    f32 a;                      /* 0x00 */
    f32 p4;
    f32 b;                      /* 0x08 */
    char pC[0x20 - 0xC];
} Slot;

typedef struct Clips {
    char p0[0x2B4];
    void *hit;                  /* 0x2B4 */
    char p2B8[0x2F4 - 0x2B8];
    void *grab;                 /* 0x2F4 */
} Clips;

typedef struct Hero {
    VE *vtable;                 /* 0x000 */
    char p4[0xA8 - 4];
    char anim[4];               /* 0x0A8 */
    s8 count;                   /* 0x0AC */
    char pAD[0xB8 - 0xAD];
    Slot slots[13];             /* 0x0B8 */
    char p258[0x260 - 0x258];
    Clips *clips;               /* 0x260 */
    char p264[0x368 - 0x264];
    s32 player;                 /* 0x368 */
    char p36C[0x374 - 0x36C];
    s32 mode;                   /* 0x374 */
    char p378[4];
    s32 timer;                  /* 0x37C */
    char p380[0x407 - 0x380];
    u8 flags;                   /* 0x407 */
    char p408[0x4E8 - 0x408];
    char queue[0x630 - 0x4E8];  /* 0x4E8 */
    s32 combo;                  /* 0x630 */
    char p634[0x72C - 0x634];
    State *states[22];          /* 0x72C */
    s32 state;                  /* 0x784 */
    s32 p788;
    s32 next;                   /* 0x78C */
} Hero;

typedef struct Self {
    Hero *hero;
} Self;

typedef struct Pad {
    char p0[0xC];
    s32 held;                   /* 0x0C */
    s32 pressed;                /* 0x10 */
} Pad;

typedef struct Player {
    s32 type;                   /* 0x00 */
    char p4[0xB8 - 4];
} Player;

extern Player D_006C2D60[2];
extern s32 D_003FACE0[];
extern s32 D_003FACE8[];
extern s32 D_003FACF0[2] ;
extern s32 D_003FACF8[];
extern s32 D_003FAD00[2] ;
extern s32 D_003FAA60;

extern s32 FUN_001ca4f0(Hero *hero);
extern void *handle_target(void *handle);
extern void handle_set(Handle *h, void *obj);
extern void list_free_all(Handle *h);
extern s64 actor_get_flags(void *obj);
extern s32 FUN_001c98d8(Hero *hero, Pad *pad);
extern void FUN_001ca728(Hero *hero);
extern void FUN_001caf90(Hero *hero, s32 v);
extern s32 FUN_001cd490(s32 player);
extern void FUN_001ce040(void *queue, s32 anim, s32 flag);
extern void FUN_00106938(void *anim, void *clip, s32 flags, f32 in, f32 out);
extern void FUN_001ca4e8(Hero *hero, s32 v);
extern s32 FUN_001c7a98(s32 player, s32 state, Hero *hero);

#define VCALL(o, n, type) ((type)(o)->vtable[n].fn)
#define VSELF(o, n) ((void *)((char *)(o) + (o)->vtable[n].delta))

static inline void *target_ref(Hero *hero)
{
    VObj *t = VCALL(hero, 37, VObj *(*)(void *))(VSELF(hero, 37));

    return VCALL(t, 3, void *(*)(void *))(VSELF(t, 3));
}

static inline void handle_init(Handle *h, void *ref)
{
    h->obj = 0;
    handle_set(h, handle_target(ref));
}

static inline void set_state(Hero *hero, s32 s)
{
    State *st = hero->states[hero->state];

    if (VCALL(st, 5, s32 (*)(void *, s32))(VSELF(st, 5), s))
        hero->next = s;
}

static inline const s8 *min_s8(const s8 *a, const s8 *b)
{
    return *b < *a ? b : a;
}

static inline void clamp_count(s8 *v, s8 hi)
{
    *v = *min_s8(v, &hi);
}

static inline s32 hit(Pad *pad, s32 *tab, s32 p) { return (pad->pressed & tab[p]) != 0; }
static inline s32 held(Pad *pad, s32 p) { s32 m = D_003FAD00[p]; return pad->held & m; }
void FUN_001d4b08(Self *self, Pad *pad)
{
    s32 kind = FUN_001ca4f0(self->hero);
    Handle h;
    u64 down;

    handle_init(&h, target_ref(self->hero));
    down = h.obj != 0 ? ((u64)actor_get_flags(handle_target(target_ref(self->hero))) >> 34) & 1 : 0;
    if (FUN_001c98d8(self->hero, pad) != 0 && !down) {
        FUN_001ca728(self->hero);
        FUN_001caf90(self->hero, 0);
        set_state(self->hero, 0x11);
    } else if (hit(pad, D_003FACF0, self->hero->player) && FUN_001cd490(self->hero->player)) {
        set_state(self->hero, 0xA);
        self->hero->combo = 0;
    } else {
        Hero *hero = self->hero;

        if (pad->pressed & D_003FACE0[hero->player]) {
            if (D_006C2D60[hero->player].type != 2) {
                if (kind == 1)
                    goto throw_target;
                if (kind == 4)
                    FUN_001ce040(hero->queue, 6, 1);
                else
                    FUN_001ce040(hero->queue, 1, 1);
            }
        } else if (pad->pressed & D_003FACE8[hero->player]) {
            if (D_006C2D60[hero->player].type != 2) {
                if (kind == 1) {
                throw_target:
                    if (!(actor_get_flags(handle_target(target_ref(hero))) & ((s64)1 << 34)))
                        FUN_001ce040(self->hero->queue, 7, 1);
                } else if (kind == 4) {
                    FUN_001ce040(hero->queue, 6, 1);
                } else {
                    FUN_001ce040(hero->queue, 2, 1);
                }
            }
        } else if (pad->pressed & D_003FACF8[hero->player]) {
            if (kind == 1) {
                if (!(actor_get_flags(handle_target(target_ref(hero))) & ((s64)1 << 34))) {
                    FUN_00106938(self->hero->anim, self->hero->clips->hit, 0x802, 0.02f, 0.05f);
                    FUN_001ca4e8(self->hero, 2);
                }
            } else if (kind == 4) {
                FUN_00106938(hero->anim, hero->clips->grab, 0x802, 0.02f, 0.05f);
                FUN_001ca4e8(self->hero, 5);
            }
        } else if (hero->flags & 1) {
            if (hero->mode == 1
                || (held(pad, hero->player) && !(D_003FAA60 & 0x10000000))) {
                if (FUN_001c7a98(hero->player, hero->state, hero)) {
                    FUN_001ca728(self->hero);
                    FUN_001caf90(self->hero, 0);
                    self->hero->timer = 0;
                    set_state(self->hero, 0xF);
                    {
                        Hero *o = self->hero;
                        s32 i;

                        clamp_count(&o->count, 4);
                        for (i = 1; i < self->hero->count; i++) {
                            self->hero->slots[i].a = self->hero->slots[i].b = 0.0f;
                        }
                    }
                    self->hero->slots[0].a = 1.0f;
                    self->hero->slots[0].b = 1.0f;
                }
            }
        }
    }
    list_free_all(&h);
}
