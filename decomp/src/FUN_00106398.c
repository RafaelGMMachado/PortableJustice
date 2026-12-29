/* Dispara os eventos de som [first, last); eventos do mesmo grupo (1..6) sao sorteados entre si. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 f0;
    s16 sound;
    s16 f6;
    s8 group;
    u8 f9, fA, fB, fC, fD, fE, fF;
    s32 f10, f14, f18;
} Event;

typedef struct {
    s32 f0;
    void *data;
} Sound;

typedef struct {
    u8 pad0[0x34];
    Sound *sounds;
    Event *events;
} Obj;

extern struct { u32 seed; } D_003F7278;
extern void (*D_003FA914)(s32, V3 *);
extern char D_003C97B0[];

void debug_print(s32, const char *, ...);
void anim_play_event_sound(void *, V3 *, Event *, s32);

static inline f32 rnd(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(u16)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

void anim_fire_sound_events(Obj *o, s32 first, s32 last, V3 *pos)
{
    s8 mask = 0;
    s32 i, j, count, n;
    Event *e;

    for (i = first; i < last; i++) {
        e = &o->events[i];
        if (e->group >= 1 && e->group <= 6) {
            if ((mask >> e->group) & 1) continue;
            count = 1;
            for (j = i + 1; j < last; j++) {
                if (o->events[j].group == e->group) count++;
            }
            if (1.0f / (f32)count < rnd()) continue;
            mask |= 1 << e->group;
        }
        n = e->sound;
        if (n >= 0) {
            if (o->sounds[n].data == 0) {
                debug_print(8, D_003C97B0);
            } else {
                anim_play_event_sound(o->sounds[n].data, pos, e, e->fF);
            }
        } else if (n < -1) {
            if (D_003FA914 != 0) {
                V3 tmp = *pos;
                D_003FA914(n, &tmp);
            }
        }
    }
}
