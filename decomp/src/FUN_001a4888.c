/* Atualiza os 32 emissores de som: desliga os sem evento, atualiza a posicao e o volume de cada voz. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 f0;
    s32 f4[6];
} Event;

typedef struct {
    u8 pad0[0x38];
    Event *events;
} Obj;

typedef struct {
    s16 delta;
    s16 index;
    V3 *(*fn)(void *);
} VtEntry;

typedef struct {
    VtEntry e0;
    VtEntry pos;
} VTable;

typedef struct {
    VTable *vt;
} Body;

typedef struct {
    u8 pad0[0xC];
    Body *body;
} Actor;

typedef struct {
    Obj *obj;
    u8 pad4[0x1A];
    s16 event;
} Anim;

typedef struct {
    s32 f0;
    s8 active;
    s8 f5;
    u16 flags;
    Anim anim;
    Actor *actor;
    V3 pos;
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
    s32 f0;
    u16 flags;
    s16 owner;
    s16 id;
    s16 fA;
    s32 fC;
    f32 vol;
} Voice;

extern Emitter D_00696A10[];
extern Voice D_006979D8[];
extern V3 D_006BC8F0;
extern s32 D_003F7FB4;
extern f32 D_003F7FB8;
asm(".extern D_003F7FB4, 4");
asm(".extern D_003F7FB8, 4");

s32 game_is_paused(void);
void FUN_001a4038(s32);
void FUN_00106c80(Emitter *, V3 *, s32, s32);
void FUN_001a3d50(V3 *pos, f32 *left, f32 *right, f32 minDist, f32 maxDist);
void FUN_001a3c58(s32 voice, f32 left, f32 right);

void FUN_001a4888(void)
{
    s32 i, j, k;
    s32 paused = game_is_paused();

    for (i = 0; i < 32; i++) {
        Emitter *s = &D_00696A10[i];

        if (!s->active) continue;
        if (!s->f3C) {
            Anim *a = &s->anim; Event *ev = a->obj->events;
            if (ev == 0 || ev[a->event].f0 == 0x7FFFFFFF || (s->flags & 0x80)) {
                s->active = 0;
                for (j = 0; j < 43; j++) {
                    Voice *v = &D_006979D8[j];
                    if (v->flags & 4) {
                        if ((v->flags & 0x10) && v->owner == i && v->id == s->id) FUN_001a4038(j);
                    }
                }
                continue;
            }
        }
        if (paused && !s->f3B) continue;
        if (s->actor != 0) {
            Body *b = s->actor->body;
            s->pos = *b->vt->pos.fn((char *)b + b->vt->pos.delta);
        }
        if (s->f3A) {
            s->pos = D_006BC8F0;
        }
        D_003F7FB4 = i;
        D_003F7FB8 = s->f40;
        FUN_00106c80(s, &s->pos, 0, 0);
        for (k = 0; k < 43; k++) {
            if (D_006979D8[k].owner == i) {
                V3 p;
                f32 left, right;
                p = s->pos;
                FUN_001a3d50(&p, &left, &right, s->minDist, s->maxDist);
                left *= D_006979D8[k].vol;
                right *= D_006979D8[k].vol;
                FUN_001a3c58(k, left, right);
            }
        }
    }
    D_003F7FB4 = -1;
    D_003F7FB8 = 1.0f;
}
