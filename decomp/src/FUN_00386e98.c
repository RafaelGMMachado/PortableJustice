/* Construtor de copia do heroi: base, vtables e membros um a um. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pair { s32 v[2]; } Pair;
typedef struct Handle { s32 obj; s32 key; } Handle;
typedef struct Ref {
    Handle h;
    s32 data[10];
    V3 pos;
} Ref;
typedef struct Hero {
    const void *vt;
    char p4[0x58 - 4];
    const void *vt2;
    char p5C[0x30C];
    s32 f368;
    u8 f36C;
    char p36D[0x3];
    s32 f370;
    s32 f374;
    u8 f378;
    char p379[0x3];
    f32 f37C;
    u8 f380[6];
    u8 f386;
    u8 f387;
    u8 f388;
    u8 f389;
    char p38A[0x2];
    s32 f38C;
    s32 f390;
    s32 f394;
    s32 f398;
    s32 f39C;
    u8 f3A0;
    char p3A1[0x3];
    s32 f3A4;
    s32 f3A8[5];
    s32 f3BC;
    u16 f3C0;
    u16 f3C2;
    u16 f3C4;
    u16 f3C6;
    u16 f3C8;
    char p3CA[0x2];
    s32 f3CC;
    u16 f3D0;
    u16 f3D2;
    u16 f3D4;
    u16 f3D6;
    u16 f3D8;
    char p3DA[0x2];
    s32 f3DC;
    s32 f3E0;
    s32 f3E4;
    s32 f3E8;
    s32 f3EC;
    s32 f3F0;
    s32 f3F4;
    s32 f3F8;
    s32 f3FC;
    s32 f400;
    u16 f404;
    u8 f406;
    u8 f407;
    Pair f408;
    Pair f410;
    f32 f418;
    Ref f41C;
    Ref f458;
    f32 f494;
    u8 f498;
    char p499[0x3];
    s32 f49C;
    s32 f4A0;
    char f4A4[0x28];
    f32 f4CC;
    s32 f4D0;
    char f4D4[0x14];
    char f4E8[0x60];
    char f548[0x10];
    char f558[0x10];
    char f568[0x30];
    char f598[0x14];
    char f5AC[0x30];
    char f5DC[0x1C];
    char f5F8[0x18];
    char f610[0x10];
    char f620[0x20];
    char f640[0x18];
    char f658[0x18];
    char f670[0x14];
    char f684[0x38];
    char f6BC[0x2C];
    char f6E8[0x10];
    char f6F8[0x24];
    char f71C[0x10];
    s32 f72C[19];
    f32 f778;
    s32 f77C;
    s32 f780;
    s32 f784;
    s32 f788;
    s32 f78C;
    s32 f790;
    s32 f794;
    s32 f798;
    char f79C[0x88];
    char f824[0x4];
    f32 f828;
    s32 f82C;
    s32 f830;
} Hero;

extern const char D_003B6750[], D_003B67D8[];
extern void Creature_construct_00387590(Hero *, const Hero *);
extern void FUN_00173128(Handle *);
extern void FUN_00108308(void *, const void *);
extern void PlayerStateNormal_construct(void *, const void *);
extern void PlayerStateAttack_construct_003878c0(void *, const void *);
extern void PlayerStateHitReact_construct_00387a50(void *, const void *);
extern void PlayerStateKnockDown_construct_00387a88(void *, const void *);
extern void PlayerStateKnockBack_construct_00387b58(void *, const void *);
extern void PlayerStateGetUp_construct_00387b10(void *, const void *);
extern void PlayerStateJumping_construct_00387c88(void *, const void *);
extern void PlayerStateJumpAutoHit_construct_00387d08(void *, const void *);
extern void PlayerStateFlying_construct_00387d80(void *, const void *);
extern void PlayerStateFlyStop_construct_00387dd8(void *, const void *);
extern void PlayerStateFalling_construct_00387e10(void *, const void *);
extern void PlayerStateLanding_construct_00387e70(void *, const void *);
extern void PlayerStateDeath_construct_00387ac0(void *, const void *);
extern void PlayerStateBlocking_construct_00387bd8(void *, const void *);
extern void PlayerStateLiftObject_construct_00387ec0(void *, const void *);
extern void PlayerStateLiftSwingable_construct_00387f58(void *, const void *);
extern void PlayerStateTemp_construct_00388010(void *, const void *);
extern void PlayerStateCasting_construct_00387c20(void *, const void *);
extern void PlayerStateMiniGame_construct_00387fd8(void *, const void *);
extern void StandardMaster_construct_00387428(void *, const void *);
extern void FUN_00174900(void *, const void *);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void handle_release(Handle *h)
{
    if (h->obj != 0 || h->key != 0) {
        h->obj = 0;
        h->key = 0;
        FUN_00173128(h);
    }
}

static inline void ref_copy(Ref *d, const Ref *s)
{
    v3_zero(&d->pos);
    *d = *s;
    handle_release(&d->h);
}

Hero *Player_construct_00386e98(Hero *self, const Hero *o)
{
    Creature_construct_00387590(self, o);
    self->vt2 = D_003B6750;
    self->vt = D_003B67D8;
    self->f368 = o->f368;
    self->f36C = o->f36C;
    self->f370 = o->f370;
    self->f374 = o->f374;
    self->f378 = o->f378;
    self->f37C = o->f37C;
    {
        u8 *d = self->f380;
        s32 n = 5;
        const u8 *s = o->f380;

        for (; n != -1; n--)
            *d++ = *s++;
    }
    self->f386 = o->f386;
    self->f387 = o->f387;
    self->f388 = o->f388;
    self->f389 = o->f389;
    self->f38C = o->f38C;
    self->f390 = o->f390;
    self->f394 = o->f394;
    self->f398 = o->f398;
    self->f39C = o->f39C;
    self->f3A0 = o->f3A0;
    self->f3A4 = o->f3A4;
    {
        s32 *d = self->f3A8;
        s32 n = 4;
        const s32 *s = o->f3A8;

        for (; n != -1; n--)
            *d++ = *s++;
    }
    self->f3BC = o->f3BC;
    self->f3C0 = o->f3C0;
    self->f3C2 = o->f3C2;
    self->f3C4 = o->f3C4;
    self->f3C6 = o->f3C6;
    self->f3C8 = o->f3C8;
    self->f3CC = o->f3CC;
    self->f3D0 = o->f3D0;
    self->f3D2 = o->f3D2;
    self->f3D4 = o->f3D4;
    self->f3D6 = o->f3D6;
    self->f3D8 = o->f3D8;
    self->f3DC = o->f3DC;
    self->f3E0 = o->f3E0;
    self->f3E4 = o->f3E4;
    self->f3E8 = o->f3E8;
    self->f3EC = o->f3EC;
    self->f3F0 = o->f3F0;
    self->f3F4 = o->f3F4;
    self->f3F8 = o->f3F8;
    self->f3FC = o->f3FC;
    self->f400 = o->f400;
    self->f404 = o->f404;
    self->f406 = o->f406;
    self->f407 = o->f407;
    self->f408 = o->f408;
    self->f410 = o->f410;
    self->f418 = o->f418;
    ref_copy(&self->f41C, &o->f41C);
    ref_copy(&self->f458, &o->f458);
    self->f494 = o->f494;
    self->f498 = o->f498;
    self->f49C = o->f49C;
    self->f4A0 = o->f4A0;
    FUN_00108308(self->f4A4, o->f4A4);
    self->f4CC = o->f4CC;
    self->f4D0 = o->f4D0;
    PlayerStateNormal_construct(self->f4D4, o->f4D4);
    PlayerStateAttack_construct_003878c0(self->f4E8, o->f4E8);
    PlayerStateHitReact_construct_00387a50(self->f548, o->f548);
    PlayerStateKnockDown_construct_00387a88(self->f558, o->f558);
    PlayerStateKnockBack_construct_00387b58(self->f568, o->f568);
    PlayerStateGetUp_construct_00387b10(self->f598, o->f598);
    PlayerStateJumping_construct_00387c88(self->f5AC, o->f5AC);
    PlayerStateJumpAutoHit_construct_00387d08(self->f5DC, o->f5DC);
    PlayerStateFlying_construct_00387d80(self->f5F8, o->f5F8);
    PlayerStateFlyStop_construct_00387dd8(self->f610, o->f610);
    PlayerStateFalling_construct_00387e10(self->f620, o->f620);
    PlayerStateLanding_construct_00387e70(self->f640, o->f640);
    PlayerStateDeath_construct_00387ac0(self->f658, o->f658);
    PlayerStateBlocking_construct_00387bd8(self->f670, o->f670);
    PlayerStateLiftObject_construct_00387ec0(self->f684, o->f684);
    PlayerStateLiftSwingable_construct_00387f58(self->f6BC, o->f6BC);
    PlayerStateTemp_construct_00388010(self->f6E8, o->f6E8);
    PlayerStateCasting_construct_00387c20(self->f6F8, o->f6F8);
    PlayerStateMiniGame_construct_00387fd8(self->f71C, o->f71C);
    {
        s32 *d = self->f72C;
        s32 n = 18;
        const s32 *s = o->f72C;

        for (; n != -1; n--)
            *d++ = *s++;
    }
    self->f778 = o->f778;
    self->f77C = o->f77C;
    self->f780 = o->f780;
    self->f784 = o->f784;
    self->f788 = o->f788;
    self->f78C = o->f78C;
    self->f790 = o->f790;
    self->f794 = o->f794;
    self->f798 = o->f798;
    StandardMaster_construct_00387428(self->f79C, o->f79C);
    FUN_00174900(self->f824, o->f824);
    self->f828 = o->f828;
    self->f82C = o->f82C;
    self->f830 = o->f830;
    return self;
}
