/* Reserva a memoria dos tres canais de musica: junta canais num bloco so enquanto couber no maior bloco
   livre; os que sobrarem ficam sem memoria. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Part {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 x24;
    s32 x28;
    s32 x2c;
    s32 flags;
} Part;

typedef struct Chan {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 flags;
    s32 free;
    s32 x2c;
    s32 bufSize;    /* 0x30 */
    s32 buf;        /* 0x34 */
    s32 x38;
    s32 x3c;
    s32 rate;
    Part parts[8];
    s32 count;
} Chan;

typedef struct Msg { s32 chan, buf, size; } Msg;

extern Chan D_0069ACD0[];
extern s32 D_003A5CC0[];
extern s32 D_0069ACC0[];
extern char D_003D3310[], D_003D3330[], D_003D3358[], D_003D3368[];
extern s32 FUN_00352f10(void);
extern s32 sceSifAllocIopHeap(s32);
extern s32 FUN_001a0e20(s32, void *, s32);
extern void debug_print(s32, const char *, ...);

static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

void stream_alloc_buffers(void)
{
    Msg m;
    s32 need, avail;
    s32 chan = 0;
    s32 blocks = 0;
    s32 j, k, e;

    for (;;) {
        s32 n, size, buf;
        s32 i, end;
        s32 total, lim;

        avail = FUN_00352f10();
        debug_print(8, D_003D3310, avail >> 10);
        if (avail < 0x4000)
            break;
        need = D_003A5CC0[chan] + 0x1000;
        total = need;
        n = 1;
        i = chan + 1;
        lim = avail;
        while (i < 3) {
            if (lim >= total + D_003A5CC0[i] + 0x1000) {
                n++;
                end = total + 0x1000;
                total = end + D_003A5CC0[i];
            } else {
                break;
            }
            i++;
        }
        need = total;
        size = *imin(&need, &avail);
        buf = sceSifAllocIopHeap(size);
        D_0069ACC0[blocks++] = buf;
        if (n == 1) {
            D_0069ACD0[chan].buf = buf + 0x800;
            D_0069ACD0[chan].bufSize = size - 0x1000;
            chan++;
        } else {
            for (k = 0; k < n; k++) {
                D_0069ACD0[chan].buf = buf + 0x800;
                D_0069ACD0[chan].bufSize = D_003A5CC0[k];
                end = buf + 0x1000;
                buf = end + D_003A5CC0[k];
                chan++;
            }
        }
        if (chan >= 3)
            break;
    }
    for (e = chan; e < 3; e++) {
        D_0069ACD0[e].buf = 0;
        D_0069ACD0[e].bufSize = 0;
    }
    debug_print(8, D_003D3330, blocks);
    for (j = 0; j < 3; j++) {
        debug_print(8, D_003D3358, j, D_0069ACD0[j].buf, D_0069ACD0[j].bufSize);
        D_0069ACD0[j].x14 = 0;
        D_0069ACD0[j].name[0] = 0;
        m.chan = j;
        m.buf = D_0069ACD0[j].buf;
        m.size = D_0069ACD0[j].bufSize;
        debug_print(8, D_003D3368, j, m.size);
        FUN_001a0e20(0x30, &m, sizeof(m));
    }
    FUN_001a0e20(0x20, 0, 0);
}
