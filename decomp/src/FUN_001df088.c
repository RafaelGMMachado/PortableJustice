#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vec1df088 {
    s32 x;
    s32 y;
    s32 z;
} Vec1df088;

typedef struct Flags1df088 {
    s32 unk0;
    s32 unk4;
} Flags1df088;

typedef struct Obj1df088 {
    void *vtable;
    char unk4[0x20];
    char unk24[0x28];
    char unk4C[0x20];
    char unk6C[0x28];
    Vec1df088 unk94;
    Vec1df088 unkA0;
    Vec1df088 unkAC;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    char padD4[0x20];
    char unkF4[8];
    char unkFC[8];
    char unk104[8];
    char unk10C[8];
    char pad114[0xC];
    s32 unk120;
    Vec1df088 unk124;
    Vec1df088 unk130;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15C;
    char pad160[0x18];
    Flags1df088 unk178;
    char pad180[0x6C];
    s32 unk1EC;
    char pad1F0[8];
    f32 unk1F8;
} Obj1df088;

extern char D_003B8028[];
extern char D_003D8868[];
extern char D_003D8878[];
extern char D_003F88C0[];
extern char D_003F88C8[];

extern void PlayerBot_construct(void *);
extern void PlayerBotStateNormal_construct(void *);
extern void PlayerBotStateAttack_construct(void *);
extern void PlayerBotStateKnockBack_construct(void *);
extern void StandardTarget_construct(void *);
extern void handle_set(s32 *, s32);
extern void string_key_make(void *, const char *);
extern void StandardPlayerBot_v5(Obj1df088 *, s32);

static inline void vec_zero(Vec1df088 *v) {
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static inline void handle_init(s32 *h) {
    *h = 0;
    handle_set(h, 0);
}

static inline void flags_init(Flags1df088 *f) {
    f->unk0 = 0;
    f->unk4 &= ~1;
    f->unk4 &= ~0x1E;
    f->unk4 &= ~0xE0;
}

Obj1df088 *StandardPlayerBot_construct(Obj1df088 *self) {
    PlayerBot_construct(self);
    self->vtable = D_003B8028;
    PlayerBotStateNormal_construct(self->unk4);
    PlayerBotStateAttack_construct(self->unk24);
    PlayerBotStateKnockBack_construct(self->unk4C);
    StandardTarget_construct(self->unk6C);
    vec_zero(&self->unk94);
    vec_zero(&self->unkA0);
    vec_zero(&self->unkAC);
    self->unkB8 = 0;
    self->unkBC = 0;
    handle_init(&self->unkC0);
    handle_init(&self->unkC4);
    handle_init(&self->unkC8);
    handle_init(&self->unkCC);
    handle_init(&self->unkD0);
    string_key_make(self->unkF4, D_003D8868);
    string_key_make(self->unkFC, D_003F88C0);
    string_key_make(self->unk104, D_003F88C8);
    string_key_make(self->unk10C, D_003D8878);
    self->unk120 = 0;
    vec_zero(&self->unk124);
    vec_zero(&self->unk130);
    self->unk13C = 0;
    self->unk140 = 0;
    self->unk144 = 0;
    handle_init(&self->unk148);
    handle_init(&self->unk14C);
    self->unk150 = 0;
    self->unk154 = 0;
    self->unk158 = 1;
    self->unk15C = 0;
    flags_init(&self->unk178);
    handle_init(&self->unk1EC);
    StandardPlayerBot_v5(self, 0);
    self->unk1F8 = 1.0f;
    return self;
}
