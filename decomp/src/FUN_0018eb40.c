asm(".extern D_003F7EAC, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct RGBA { u8 r, g, b, a; } RGBA;

struct Snd {                /* 0x400 + ... = 1040 bytes */
    char p0[0x400];
    s16 id;                 /* 0x400 */
    char p402[0xE];
};

struct Ent {                /* 0x734 bytes */
    char p0[0x700];
    V3 pos;                 /* 0x700 */
    V3 dir;                 /* 0x70C */
    f32 f718;               /* 0x718 */
    f32 f71C;               /* 0x71C */
    struct Snd *s0;         /* 0x720 */
    struct Snd *s1;         /* 0x724 */
    s32 t;                  /* 0x728 */
    s8 used;                /* 0x72C */
    u8 lvl;                 /* 0x72D */
    u8 f72E;                /* 0x72E */
    u8 p72F;
    s32 id;                 /* 0x730 */
};

extern struct Ent D_006048D8[];
extern struct Snd D_00657480[];
extern s32 D_003FAFB0;
extern s32 D_003F736C;
extern s32 D_003F7EAC;

extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018df68(s16, V3 *);
extern void FUN_0018e298(s16);
extern void FUN_0018e450(struct Ent *, f32, s8);

static inline s32 *imin(s32 *a, s32 *b)
{
    return *b < *a ? b : a;
}

s32 FUN_0018eb40(BYREF_PARAM(V3, pos), BYREF_PARAM(V3, dir), s32 kind, s32 lvl, u32 col, f32 fa, f32 fb)
{ BYREF_LOCAL(V3, pos) BYREF_LOCAL(V3, dir)
    s32 i;
    struct Ent *e;
    s32 r;
    u32 cr = col & 0xFF;
    u32 cg = (col & 0xFF00) >> 8;
    u32 cb = (col >> 16) & 0xFF;
    u32 ca = col >> 24;
    s32 five;
    s32 id;

    for (i = 0; i < 40; i++)
        if (!D_006048D8[i].used)
            break;
    if (i == 40)
        return 0;

    e = &D_006048D8[i];
    e->used = 1;
    r = FUN_0018de00(0, kind, 1.0f, 5, cr, cg, cb, ca);
    if (!r) {
        e->used = 0;
        return 0;
    }
    e->s0 = &D_00657480[(u8)r];
    FUN_0018df68(e->s0->id, &pos);
    r = FUN_0018de00(0, kind, 1.0f, 5, cr, cg, cb, ca);
    if (!r) {
        FUN_0018e298(e->s0->id);
        e->s0 = 0;
        e->used = 0;
        return 0;
    }
    e->s1 = &D_00657480[(u8)r];
    FUN_0018df68(e->s1->id, &pos);
    e->pos = pos;
    e->dir = dir;
    e->f71C = fb;
    e->f718 = fa;
    five = 5;
    lvl = *imin(&five, &lvl);
    D_003FAFB0 = 0;
    e->lvl = lvl;
    FUN_0018e450(e, fa, (s8)lvl);
    e->f72E = 0;
    e->t = D_003F736C + 10;
    e->id = i | (D_003F7EAC++ << 8);
    return e->id;
}
