/* Reserva espaco para o sprite no anel de memoria de textura, expulsando os mais antigos.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef union Rel { s32 off; u8 *ptr; s32 *words; union Rel *rel; } Rel;

typedef struct FSprite {
    s16 width;      /* 0x00 */
    char p2[2];
    u16 blocks;     /* 0x04 */
    u16 size;       /* 0x06 */
    u16 flags;      /* 0x08 */
    u16 magic;      /* 0x0A */
    char pC[4];
    Rel data;       /* 0x10 */
    s32 cache;      /* 0x14 */
    s16 vram;       /* 0x18 */
    s16 slot;       /* 0x1A */
    s32 frame;      /* 0x1C: quadro do ultimo uso; -1 ao carregar */
} FSprite;

typedef struct Slot {
    FSprite *owner;
    s16 start;
    s16 end;
    s16 busy;
    s16 fA;
} Slot;

extern Slot D_006B44C0[];
extern s32 D_003FB10C;
extern struct { s32 v; } D_003FB114;
extern struct { s32 v; } D_003FB118;
extern u16 D_003FAA84;

#define LAST D_006B44C0[(D_003FB114.v - 1) & 15]
#define FIRST D_006B44C0[D_003FB118.v]

void texture_reserve(FSprite *s)
{
    s32 n = s->blocks;
    s32 start;
    s32 next;
    Slot *p;

    if (n == 0)
        n = 1;
    if (D_003FB114.v != D_003FB118.v && D_003FB10C - LAST.end >= n) {
        start = LAST.end;
    } else {
        start = 0;
        while (FIRST.start > LAST.start) {
            if (FIRST.busy)
                return;
            FIRST.owner->vram = 0;
            D_003FB118.v = (D_003FB118.v + 1) & 15;
        }
    }
    while (D_003FB118.v != D_003FB114.v && (p = &FIRST, p->start >= start && p->start < start + n)) {
        if (p->busy)
            return;
        p->owner->vram = 0;
        D_003FB118.v = (D_003FB118.v + 1) & 15;
    }
    next = (D_003FB114.v + 1) & 15;
    if (next == D_003FB118.v) {
        if (D_006B44C0[next].busy)
            return;
        D_006B44C0[next].owner->vram = 0;
        D_003FB118.v = (D_003FB118.v + 1) & 15;
    }
    D_006B44C0[D_003FB114.v].owner = s;
    D_006B44C0[D_003FB114.v].start = start;
    D_006B44C0[D_003FB114.v].busy = 0;
    D_006B44C0[D_003FB114.v].end = start + n;
    s->vram = D_003FAA84 + start;
    s->slot = D_003FB114.v;
    D_003FB114.v = next;
}
