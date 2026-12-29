#include "../include/common.h"

typedef struct Block { struct Block *next; } Block;

typedef struct Particle {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
    u16 vx, vy, vz; /* 0x08 */
    u16 unkE;       /* 0x0E */
} Particle;

typedef struct Group {
    Block *head;    /* 0x00 */
    Block *tail;    /* 0x04 */
    s32 first;      /* 0x08 */
    s32 used;       /* 0x0C */
} Group;

typedef struct Packet {
    u32 *cur;       /* 0x00 */
    u32 *tag;       /* 0x04 */
    u32 *gif;       /* 0x08 */
} Packet;

extern Block D_00616AF8[];
extern Particle D_00616C00[][256];

static inline void pk_begin(Packet *p)
{
    p->tag = p->cur;
    p->cur += 2;
}

static inline void pk_word(Packet *p, u32 v)
{
    *p->cur++ = v;
}

static inline void pk_align(Packet *p, s32 at)
{
    u8 *c = (u8 *)p->cur;

    while (((__PTRDIFF_TYPE__)c & 0xF) != at) {
        *c++ = 0;
    }
    p->cur = (u32 *)c;
}

static inline void pk_align12(Packet *p)
{
    u8 *c = (u8 *)p->cur;

    while (((__PTRDIFF_TYPE__)c & 0xF) != 0xC) {
        *c++ = 0;
    }
    p->cur = (u32 *)c;
}

static inline void pk_end(Packet *p)
{
    *(u64 *)p->tag = ((((u64 *)p->cur - (u64 *)p->tag) - 2) >> 1) | 0x10000000;
}

static inline void pk_ad(Packet *p, u64 data, u64 reg)
{
    ((u64 *)p->cur)[0] = data;
    ((u64 *)p->cur)[1] = reg;
    p->cur += 4;
}

static inline void pk_gif_begin(Packet *p, u64 lo, u64 hi)
{
    ((u64 *)p->cur)[0] = lo;
    ((u64 *)p->cur)[1] = hi;
    p->gif = p->cur;
    p->cur += 4;
}

static inline void pk_gif_end(Packet *p)
{
    *(u64 *)p->gif |= (((u64 *)p->cur - (u64 *)p->gif) - 2) >> 1;
}

#define PK_STATE(p, alpha) do { \
    pk_begin(p); \
    pk_word(p, 0x11000000); \
    pk_align12(p); \
    pk_word(p, 0x50000002); \
    pk_gif_begin(p, ((u64)0x8000 << 45) | 0x8000, 0xE); \
    pk_ad(p, alpha, 0x42); \
    pk_gif_end(p); \
    pk_end(p); \
} while (0)

static inline void pk_ref(Packet *p, s32 addr, s32 qwc, u32 id)
{
    ((u64 *)p->cur)[0] = ((u64)addr << 32) | id | qwc;
    ((u64 *)p->cur)[1] = 0;
    p->tag = p->cur;
    p->cur += 4;
}

static inline u32 vif_unpack(u32 addr, u32 num, u32 vn, u32 vl, u32 cmd)
{
    return addr | (num << 17) | vn | vl | cmd;
}

void FUN_00190028(Packet *p, Group (*g)[4])
{
    s32 pass;
    s32 i;

    for (pass = 0; pass < 3; pass++) {
        switch (pass) {
        case 1:
            PK_STATE(p, 0x48);
            break;
        case 0:
            PK_STATE(p, 0x44);
            break;
        case 2:
            pk_begin(p);
            pk_word(p, 0x14000022);
            pk_word(p, 0x11000000);
            pk_end(p);
            break;
        }
        for (i = 0; i < 4; i++) {
            Group *gr = &g[pass][i];
            Block *head = gr->head;

            if (head != 0) {
                Block *b = head;
                Block *tail = gr->tail;
                s32 first = gr->first;
                s32 used = gr->used;
                s32 n;

                while (1) {
                    s32 start = 0;
                    s32 end;
                    if (b == head) start = first;
                    start &= ~0x1F;
                    end = b != tail ? 0x100 : ((used + 0x1E) & ~0x1F) - 1;
                    { s32 addr = ((b - D_00616AF8) << 12) + start * 16 + (s32)(__PTRDIFF_TYPE__)D_00616C00; pk_ref(p, addr, end - start, 0x30000000); }
                    if (b == tail) {
                        break;
                    }
                    b = b->next;
                }
                pk_begin(p);
                n = ~used & 0x1F;
                if (n < 0x1E) {
                    s32 k = (0x1E - n) * 2;

                    pk_word(p, vif_unpack(((used - 2) >> 5) & 1 ? k + 0x80 : k + 0x240, n,
                                          0x02000000, 0x0C000000, 0x60000000));
                    { s32 j; for (j = 0; j < n * 2; j++) {
                        pk_word(p, 0);
                    } }
                }
                pk_word(p, 0x14000017);
                pk_word(p, 0x11000000);
                pk_align(p, 0);
                pk_end(p);
            }
        }
    }
}
