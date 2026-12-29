/* Comeca o efeito do estado atual do objeto para o personagem do ator. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { u8 pad0[0x1C]; s32 time; u8 pad20[0xAC - 0x20]; } Entry;
typedef struct {
    u8 pad0[0xC];
    s32 state;
    s32 f10;
    s32 f14;
    Entry *entry;
    s32 f1C;
    s32 time;
    s32 f24;
} Self;
typedef struct { u8 pad0[0x21C]; s32 kind; } Actor;

extern Entry D_006CD040[];
extern Entry D_006CD248[];
extern Entry D_006CD450[];
extern Entry D_006CD658[];
extern Entry D_006CD860[];
extern char D_003E9D68[];
extern char D_003E9D80[];
extern char D_003E9D90[];
extern char D_003E9DB8[];
extern char D_003E9DD0[];
extern char D_003E9DE8[];
extern char D_003E9C78[];
extern char D_003E9DA8[];

extern void FUN_00306fe8(Self *, Actor *, const char *);
extern void FUN_001a5a88(char *, char *, void *, f32);

#define start(self, actor, name, table, kind) ({ \
    self->entry = &table[kind]; \
    self->time = table[kind].time; \
    FUN_00306fe8(self, actor, name); \
})

static inline s32 kind_of(Actor *a)
{
    return a->kind;
}

void GuardianAttackState_MeleeAttack_v2(Self *self, Actor *actor)
{
    s32 kind;

    self->f1C = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->time = 0;
    kind = kind_of(actor);
    if (self->state == 0) {
        start(self, actor, D_003E9D68, D_006CD040, kind);
    } else if (self->state == 1) {
        self->entry = &D_006CD248[kind];
        {
            const char *name = kind == 0 ? D_003E9D80 : D_003E9D90;

            self->time = D_006CD248[kind].time;
            FUN_00306fe8(self, actor, name);
        }
        if (kind == 2)
            FUN_001a5a88(D_003E9C78, D_003E9DA8, actor, 1.0f);
    } else if (self->state == 2) {
        start(self, actor, D_003E9DB8, D_006CD450, kind);
    } else if (self->state == 3) {
        start(self, actor, D_003E9DD0, D_006CD658, kind);
    } else {
        start(self, actor, D_003E9DE8, D_006CD860, kind);
    }
    self->f24 = 0;
}
