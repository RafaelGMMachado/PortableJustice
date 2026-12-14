#include "../include/common.h"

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

extern s32 FUN_00378d18(const char *, const char *);
extern char *FUN_00378eb8(const char *, const char *);
extern u32 FUN_003751d8(const char *);
extern void *FUN_0017b380(s32);
extern void *FUN_0025a200(void *, Actor2c9a10 *);
extern s64 FUN_00188fc8(Actor2c9a10 *);
extern void FUN_00188fd0(Actor2c9a10 *, s64);
extern void *FUN_00188550(Actor2c9a10 *, const char *, Vec2c9a10 *, void *);
extern void *FUN_002bf378(void *);
extern void FUN_00258288(Actor2c9a10 *);
extern Actor2c9a10 *FUN_00304f58(void *, s32, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002cc930(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002df468(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002f9d90(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002eab80(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002e5680(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002e5e70(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002f6900(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002c4c18(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_00312ee8(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_00309d68(void *, const char *, Vec2c9a10, s16, void *);
extern Actor2c9a10 *FUN_002c0190(void *, const char *, Vec2c9a10, s16, void *);

static inline Actor2c9a10 *make_marker(Actor2c9a10 *p, const char *name, Vec2c9a10 pos, void *owner) {
    FUN_00188550(p, name, &pos, owner);
    p->vtable = D_003C2B30;
    FUN_002bf378(p->unk58);
    FUN_00258288(p);
    return p;
}

Actor2c9a10 *FUN_002c9a10(const char *name, Vec2c9a10 pos, s16 angle, void *owner) {
    Actor2c9a10 *p;

    if (FUN_00378d18(name, D_003E6EA8) == 0) {
        D_003F9A88 = FUN_002cc930(FUN_0017b380(0x858), name, pos, angle, owner);
        p = D_003F9A88;
    } else if (FUN_00378d18(name, D_003E6EC0) == 0) {
        D_003F9AB0 = FUN_002df468(FUN_0017b380(0xA28), name, pos, angle, owner);
        p = D_003F9AB0;
    } else if (FUN_00378d18(name, D_003E6ED8) == 0) {
        D_003F9A90 = FUN_002f9d90(FUN_0017b380(0x518), name, pos, angle, owner);
        p = D_003F9A90;
    } else if (FUN_00378d18(name, D_003E6EE8) == 0) {
        D_003F9A94 = FUN_002eab80(FUN_0017b380(0x588), name, pos, angle, owner);
        p = D_003F9A94;
    } else if (FUN_00378d18(name, D_003E6EF8) == 0) {
        if (D_003F9A98 != 0) {
            D_003F9A9C = FUN_002e5680(FUN_0017b380(0x1308), name, pos, angle, owner);
            p = D_003F9A9C;
        } else {
            D_003F9A98 = FUN_002e5680(FUN_0017b380(0x1308), name, pos, angle, owner);
            p = D_003F9A98;
        }
    } else if (FUN_00378d18(name, D_003E6F08) == 0) {
        D_003F9AA0 = FUN_002e5e70(FUN_0017b380(0x6C0), name, pos, angle, owner);
        p = D_003F9AA0;
    } else if (FUN_00378d18(name, D_003E6F18) == 0) {
        D_003F9AA4 = FUN_002f6900(FUN_0017b380(0x5E0), name, pos, angle, owner);
        p = D_003F9AA4;
    } else if (FUN_00378d18(name, D_003E6F28) == 0) {
        p = make_marker(FUN_0017b380(0x88), name, pos, owner);
    } else if (FUN_00378d18(name, D_003E6F40) == 0) {
        D_003F9A8C = FUN_002c4c18(FUN_0017b380(0x630), name, pos, angle, owner);
        p = D_003F9A8C;
    } else if (FUN_00378eb8(name, D_003E6F58) != 0) {
        s32 index = name[FUN_003751d8(name) - 1] - '1';

        D_003F9AAC = FUN_00304f58(FUN_0017b380(0x488), index, name, pos, angle, owner);
        p = D_003F9AAC;
    } else if (FUN_00378d18(name, D_003E6F68) == 0) {
        D_003F9AA8 = FUN_00312ee8(FUN_0017b380(0x5E8), name, pos, angle, owner);
        p = D_003F9AA8;
    } else if (FUN_00378d18(name, D_003E6F80) == 0) {
        D_003F9AB4 = FUN_00309d68(FUN_0017b380(0x408), name, pos, angle, owner);
        p = D_003F9AB4;
    } else {
        p = FUN_002c0190(FUN_0017b380(0x488), name, pos, angle, owner);
    }
    FUN_0025a200(&D_003FBB98, p);
    FUN_00188fd0(p, FUN_00188fc8(p) | ((s64) 0x8000 << 23));
    return p;
}
