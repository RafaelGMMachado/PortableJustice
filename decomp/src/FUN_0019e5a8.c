#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; f32 (*fn)(void *, s32, s32); } VEnt;
typedef struct { u8 pad0[0x304]; s32 owner; u8 pad308[0x378 - 0x308]; VEnt *vt; } Skill;
typedef struct {
    u8 pad0[0x368];
    s32 hero;
    u8 pad36C[0x400 - 0x36C];
    s32 busy;
    u8 pad404[0x784 - 0x404];
    u32 state;
} Actor;
typedef struct { s32 id; u8 pad4[0x40]; f32 energy; f32 max; u8 pad4C[0xB8 - 0x4C]; } Team;

extern Team D_006C2D60[];
extern u8 D_004C0120[];
extern s32 D_003F736C;
extern char D_003D2EE0[];
extern s64 actor_get_flags(Actor *);
extern s32 FUN_001ccca8(s32);
extern s32 FUN_001116f0(u8 *);
extern s32 FUN_0019e5a0(void);
extern void FUN_001c87a0(s32, s32);
extern void debug_print(s32, char *, s32, s32);

static inline Team *team(s32 i) { return &D_006C2D60[i]; }
static inline f32 cost(Skill *s, s32 l, s32 h) { VEnt *e = &s->vt[4]; return e->fn((char *)s + e->delta, l, h); }
static inline s32 shared_a(s32 id, Actor *actor) {
    s32 r = 0;
    if (id == 5 || id == 7 || id == 8) r = 1;
#ifdef __mips__
    /* o original rele actor->hero depois deste teste; forma real do C++ desconhecida */
    __asm__("" : "=m"(actor->hero));
#endif
    return r;
}
static inline s32 shared(s32 id) {
    s32 r = 0;
    if (id == 5 || id == 7 || id == 8) r = 1;
    return r;
}

s32 Skill_v3(Skill *self, Actor *actor, s32 level) {
    s32 hero;
    f32 *energy;
    VEnt *e;
    char *obj;
    s32 r;

    if (level && (actor_get_flags(actor) & 0x100000)) {
        hero = actor->hero;
        if (self->owner < 0 || D_006C2D60[hero].id == self->owner || (shared_a(self->owner, actor) && shared(D_006C2D60[actor->hero].id))) {
            if (!actor->busy) {
                if (FUN_001ccca8(hero) || actor->state < 2 || actor->state == 8 || actor->state == 0x11 || actor->state == 6) {
                    if (FUN_001116f0(D_004C0120)) return 1;
                    
                    if (!(D_006C2D60[hero].energy < cost(self, level, hero))) return 1;
                    if (FUN_0019e5a0()) {
                        D_006C2D60[hero].energy = D_006C2D60[hero].max;
                        return 1;
                    }
                    if (!FUN_001ccca8(hero)) {
                        FUN_001c87a0(hero, 5);
                        debug_print(0x40, D_003D2EE0, D_003F736C, hero);
                    }
                }
            }
        }
    }
    return 0;
}
