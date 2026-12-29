#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F9A98, 4");

typedef struct Vec2c9a10 {
    f32 x;
    f32 y;
    f32 z;
} Vec2c9a10;

typedef struct Actor2c9a10 {
    void *vtable;
    char pad4[0x54];
    char unk58[4];
} Actor2c9a10;

extern Actor2c9a10 *D_003F9A88;
extern Actor2c9a10 *D_003F9A8C;
extern Actor2c9a10 *D_003F9A90;
extern Actor2c9a10 *D_003F9A94;
extern Actor2c9a10 *D_003F9A98;
extern Actor2c9a10 *D_003F9A9C;
extern Actor2c9a10 *D_003F9AA0;
extern Actor2c9a10 *D_003F9AA4;
extern Actor2c9a10 *D_003F9AA8;
extern Actor2c9a10 *D_003F9AAC;
extern Actor2c9a10 *D_003F9AB0;
extern Actor2c9a10 *D_003F9AB4;
extern void *D_003FBB98;
extern char D_003C2B30[];
extern const char D_003E6EA8[];
extern const char D_003E6EC0[];
extern const char D_003E6ED8[];
extern const char D_003E6EE8[];
extern const char D_003E6EF8[];
extern const char D_003E6F08[];
extern const char D_003E6F18[];
extern const char D_003E6F28[];
extern const char D_003E6F40[];
extern const char D_003E6F58[];
extern const char D_003E6F68[];
extern const char D_003E6F80[];

extern s32 lib_strcasecmp(const char *, const char *);
extern char *lib_strstr(const char *, const char *);
extern u32 lib_strlen(const char *);
extern void *FUN_0017b380(s32);
extern void *handle_set(void *, Actor2c9a10 *);
extern s64 actor_get_flags(Actor2c9a10 *);
extern void FUN_00188fd0(Actor2c9a10 *, s64);
extern void *GameObject_construct_00188550(Actor2c9a10 *, const char *, Vec2c9a10 *, void *);
extern void *StandardModel_construct_002bf378(void *);
extern void FUN_00258288(Actor2c9a10 *);
extern Actor2c9a10 *boss_Guardian_construct(void *, s32, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_Brainiac_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_Darkseid_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_TheKey_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_KillerFrost_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_FlyingHead_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_GorillaGrodd_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_QueenBee_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_BigBrainiac_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_Doomsday_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *boss_WMLeader_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);
extern Actor2c9a10 *ScriptActor_construct(void *, const char *, BYREF(Vec2c9a10), s16, void *);

static inline Actor2c9a10 *make_marker(Actor2c9a10 *p, const char *name, Vec2c9a10 pos, void *owner) {
    GameObject_construct_00188550(p, name, &pos, owner);
    p->vtable = D_003C2B30;
    StandardModel_construct_002bf378(p->unk58);
    FUN_00258288(p);
    return p;
}

Actor2c9a10 *FUN_002c9a10(const char *name, BYREF_PARAM(Vec2c9a10, pos), s16 angle, void *owner) { BYREF_LOCAL(Vec2c9a10, pos)
    Actor2c9a10 *p;

    if (lib_strcasecmp(name, D_003E6EA8) == 0) {
        D_003F9A88 = boss_Brainiac_construct(FUN_0017b380(0x858), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9A88;
    } else if (lib_strcasecmp(name, D_003E6EC0) == 0) {
        D_003F9AB0 = boss_Darkseid_construct(FUN_0017b380(0xA28), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AB0;
    } else if (lib_strcasecmp(name, D_003E6ED8) == 0) {
        D_003F9A90 = boss_TheKey_construct(FUN_0017b380(0x518), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9A90;
    } else if (lib_strcasecmp(name, D_003E6EE8) == 0) {
        D_003F9A94 = boss_KillerFrost_construct(FUN_0017b380(0x588), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9A94;
    } else if (lib_strcasecmp(name, D_003E6EF8) == 0) {
        if (D_003F9A98 != 0) {
            D_003F9A9C = boss_FlyingHead_construct(FUN_0017b380(0x1308), name, BYREF_ARG(pos), angle, owner);
            p = D_003F9A9C;
        } else {
            D_003F9A98 = boss_FlyingHead_construct(FUN_0017b380(0x1308), name, BYREF_ARG(pos), angle, owner);
            p = D_003F9A98;
        }
    } else if (lib_strcasecmp(name, D_003E6F08) == 0) {
        D_003F9AA0 = boss_GorillaGrodd_construct(FUN_0017b380(0x6C0), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AA0;
    } else if (lib_strcasecmp(name, D_003E6F18) == 0) {
        D_003F9AA4 = boss_QueenBee_construct(FUN_0017b380(0x5E0), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AA4;
    } else if (lib_strcasecmp(name, D_003E6F28) == 0) {
        p = make_marker(FUN_0017b380(0x88), name, pos, owner);
    } else if (lib_strcasecmp(name, D_003E6F40) == 0) {
        D_003F9A8C = boss_BigBrainiac_construct(FUN_0017b380(0x630), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9A8C;
    } else if (lib_strstr(name, D_003E6F58) != 0) {
        s32 index = name[lib_strlen(name) - 1] - '1';

        D_003F9AAC = boss_Guardian_construct(FUN_0017b380(0x488), index, name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AAC;
    } else if (lib_strcasecmp(name, D_003E6F68) == 0) {
        D_003F9AA8 = boss_Doomsday_construct(FUN_0017b380(0x5E8), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AA8;
    } else if (lib_strcasecmp(name, D_003E6F80) == 0) {
        D_003F9AB4 = boss_WMLeader_construct(FUN_0017b380(0x408), name, BYREF_ARG(pos), angle, owner);
        p = D_003F9AB4;
    } else {
        p = ScriptActor_construct(FUN_0017b380(0x488), name, BYREF_ARG(pos), angle, owner);
    }
    handle_set(&D_003FBB98, p);
    FUN_00188fd0(p, actor_get_flags(p) | ((s64) 0x8000 << 23));
    return p;
}
