/* Move a tabela de animação para o fim da lista de uso e grava o pacote DMA que a referencia. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F7370, 4");
asm(".extern D_003FA910, 4");
#include "../include/common.h"

typedef struct Anim {
    char pad0[8];
    s16 count;              /* 0x008 */
    char pad0A[0x610 - 0x0A];
    s32 unk610;             /* 0x610 */
    struct Anim *prev;      /* 0x614 */
    struct Anim *next;      /* 0x618 */
    s32 stamp;              /* 0x61C */
} Anim;

typedef struct Pkt { u8 *p; u64 *tag; } Pkt;

extern void anim_blend_poses(Anim **slot, s32 v);
extern Anim D_004BF300;
extern Anim D_004BECC0;
extern s32 D_003F7370;
extern struct { Anim *p; } D_003FA90C;
extern Anim *D_003FA910;

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}
static inline void pkt_dma(Pkt *k, u64 c)
{
    k->tag = (u64 *)k->p;
    pkt_ad(k, 0x10000000, c);
}
static inline void pkt_ref(Pkt *k, void *a, s32 n)
{
    u64 v = (u64)(__SIZE_TYPE__)a << 32;
    v |= 0x30000000;
    v |= n;
    pkt_ad(k, v, 0);
}

void FUN_00107fc8(Pkt *k, Anim **slot)
{
    Anim *a;
    Anim *t = *slot;
    char pad[16];

    if (t == &D_004BF300) {
        *slot = 0;
        t->unk610 = 0;
    }
    if (*slot == 0)
        anim_blend_poses(slot, 1);
    a = *slot;
    if (a) {
        a->stamp = D_003F7370;
        if (a->next) {
            if (a->prev)
                a->prev->next = a->next;
            else
                D_003FA910 = a->next;
            a->next->prev = a->prev;
            a->prev = D_003FA90C.p;
            D_003FA90C.p->next = a;
            D_003FA90C.p = a;
            a->next = 0;
        }
    } else {
        a = &D_004BECC0;
    }
    pkt_ref(k, a, (s32)(a->count * 0x18 + 0x1F) >> 4);
    pkt_dma(k, 0x1400003A);
}
