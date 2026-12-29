#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7FB4, 4");
asm(".extern D_003F7FB8, 4");
asm(".extern D_003F7F8C, 4");

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 index;
    s32 pad04[2];
    u32 sizeBig;
    s32 pad10[4];
    s32 pitch;
    s32 address;
} Vag;

typedef struct {
    const char *name;
    Vag *vag;
    s32 end;
    s32 bytes;
    s8 f10;
    s8 looped;
    s8 top;
    s8 f13;
} Block;

typedef struct {
    Vag *vag;
    V3 pos;
    f32 pitch;
    f32 vol;
    s32 time;
    s32 owner;
    s8 hasPos;
} Delayed;

typedef struct {
    Vag *vag;
    u16 flags;
    s16 owner;
    s16 id;
    s16 fA;
    s32 freq;
    f32 vol;
} Voice;

typedef struct {
    u8 pad0[0x38];
    u16 id;
    s8 f3A;
    s8 f3B;
    s8 f3C;
    f32 f40;
    f32 minDist;
    f32 maxDist;
    s32 f4C;
} Emitter;

typedef struct {
    s8 word;
    s8 bit;
} Bit3a5c68;

extern s32 D_003FB098;
extern Block D_00697D38[];
extern Delayed D_00697420[];
extern Voice D_006979D8[];
extern Emitter D_00696A10[];
extern Bit3a5c68 D_003A5C68[];
extern s32 D_003FB088[2];
extern s32 D_003FB090[2];
extern s32 D_003F7FB4;
extern f32 D_003F7FB8;
extern s32 D_003F7F8C;
extern s8 D_003F6E9F;
extern char D_003D3480[];
extern char D_003D34A0[];
extern char D_003D34E8[];
extern char D_003D3548[];

extern void debug_print(s32 type, const char *message, ...);
extern s32 FUN_001a4320(void);
extern void FUN_001a3d50(V3 *pos, f32 *left, f32 *right, f32 minDist, f32 maxDist);
extern void FUN_001a3c58(s32 voice, f32 left, f32 right);
extern void FUN_001a0c90(s32 cmd, s32 reg, s32 value);

s32 sound_play(Vag *vag, V3 *pos, f32 pitch, f32 vol, f32 delay)
{
    s32 id;
    Block *bank;
    s32 looped;
    s32 voice;
    s32 freq;
    s32 bit;
    s32 word;
    s32 reg;
    s32 i;
    Voice *v;
    V3 p;
    f32 left, right;

    if (D_003FB098 != 0) {
        return -1;
    }
    id = vag->index;
    bank = &D_00697D38[id];
    looped = bank->looped != 0;
    debug_print(8, D_003D3480, bank->name);
    if (vag->address == 0) {
        debug_print(8, D_003D34A0, bank->name);
        return -1;
    }
    if (delay > 0.0f) {
        for (i = 0; i < 32; i++) {
            Delayed *d = &D_00697420[i];

            if (d->time == 0) {
                d->vag = vag;
                if (pos != 0) {
                    d->pos = *pos;
                    d->hasPos = 1;
                } else {
                    d->hasPos = 0;
                }
                d->pitch = pitch;
                d->vol = vol * D_003F7FB8;
                d->owner = D_003F7FB4;
                d->time = D_003F7F8C + (s32)(delay * 60.0f);
                break;
            }
        }
        return -1;
    } else if (looped) {
        if (D_003F7FB4 != -1) {
            for (i = 0; i < 43; i++) {
                Voice *o = &D_006979D8[i];

                if ((o->flags & 4) && o->owner == D_003F7FB4 && o->vag == vag) {
                    debug_print(8, D_003D34E8, D_00697D38[id].name);
                    return -1;
                }
            }
        }
    }
    if (!D_003F6E9F && looped && D_003F7FB4 == -1) {
        debug_print(8, D_003D3548);
        return -1;
    }
    voice = FUN_001a4320();
    if (voice == -1) {
        return -1;
    }
    freq = vag->pitch * pitch;
    v = &D_006979D8[voice];
    v->vag = vag;
    word = D_003A5C68[voice].word;
    bit = D_003A5C68[voice].bit;
    if (!(freq > -1)) {
        freq = 0;
    }
    if (freq >= 0x4000) {
        freq = 0x3FFF;
    }
    D_006979D8[voice].freq = freq;
    v->flags = 4;
    if (D_00697D38[id].looped) {
        v->flags = 0x14;
    }
    v->owner = D_003F7FB4;
    if (D_003F7FB4 != -1) {
        v->id = D_00696A10[D_003F7FB4].id;
    }
    D_006979D8[voice].vol = vol;
    vol *= D_003F7FB8;
    if (D_003F7FB4 != -1 && D_00696A10[D_003F7FB4].f3B) {
        v->flags |= 8;
    }
    if (pos != 0) {
        if (D_003F7FB4 != -1) {
            p = *pos;
            FUN_001a3d50(&p, &left, &right, D_00696A10[D_003F7FB4].minDist, D_00696A10[D_003F7FB4].maxDist);
        } else {
            p = *pos;
            FUN_001a3d50(&p, &left, &right, 360.0f, 840.0f);
        }
    } else {
        right = left = 1.0f;
    }
    left *= vol;
    right *= vol;
    if (left <= 0.0f && right <= 0.0f && !looped) {
        return -1;
    }
    FUN_001a3c58(voice, left, right);
    reg = word | (bit << 1);
    FUN_001a0c90(1, reg | 0x200, freq);
    FUN_001a0c90(3, reg | 0x2040, vag->address);
    FUN_001a0c90(1, reg | 0x300, 0xFF);
    FUN_001a0c90(1, reg | 0x400, 0x1FC0);
    FUN_001a0c90(3, reg | 0x2140, 0x5000);
    D_003FB088[word] |= 1 << bit;
    D_003FB090[word] &= ~(1 << bit);
    return voice;
}
