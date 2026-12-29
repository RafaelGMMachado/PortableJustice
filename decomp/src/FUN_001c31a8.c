/* Inicia as animacoes das faixas do ator do heroi (variante conforme o estado). Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { s32 id; void *data; } Anim;
typedef struct { void *anim; s32 p4; f32 time; s32 pC; f32 speed; s32 p14, p18; u16 flags; u16 p1E; } Track;
typedef struct { s32 p0; u8 count; u8 pad[3]; Track track[5]; } Mixer;
typedef struct {
    u8 pad0[0xA8];
    Mixer mixer;
    u8 pad150[0x260 - 0x150];
    Anim *anims;
    u8 pad264[0x3DC - 0x264];
    s32 f3dc;
    u8 pad3E0[0x5BC - 0x3E0];
    s32 f5bc;
} Actor;
typedef struct { u8 pad[0xC]; f32 health; u8 pad10[0x5C]; Actor *actor; u8 pad70[0x48]; } Hero;

extern Hero D_006C2D60[];
extern void FUN_00108588(Mixer *, s32);

static inline void set_track(Hero *h, s32 i, s32 anim, f32 time)
{
    h->actor->mixer.track[i].time = time;
    h->actor->mixer.track[i].speed = time;
    h->actor->mixer.track[i].flags = 0x1205;
    h->actor->mixer.track[i].anim = h->actor->anims[anim].data;
}

static inline void play(Hero *h, s32 a, s32 b, s32 c)
{
    set_track(h, 0, a, 1.0f);
    set_track(h, 1, b, 0.0f);
    set_track(h, 2, c, 0.0f);
    set_track(h, 3, c, 0.0f);
    h->actor->mixer.track[4].time = 0.0f;
    h->actor->mixer.track[4].speed = 0.0f;
    h->actor->mixer.count = 4;
    FUN_00108588(&h->actor->mixer, -1);
}

void FUN_001c31a8(s32 id)
{
    Hero *h = &D_006C2D60[id];
    s32 big;

    if (h->actor != 0 && !(h->health <= 0.0f)) {
        big = 0;
        if (h->actor->f3dc != 0 || h->actor->f5bc == 2)
            big = 1;
        play(h, big ? 0x42 : 1, big ? 0x45 : 3, big ? 0x45 : 4);
    }
}
