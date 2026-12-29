/* Estatisticas do heap: totais e quanto dos blocos em uso tem o texto `filter` no rotulo, sem
   diferenciar maiusculas. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Block {
    u8 pad00[8];
    s32 size;            /* +8 */
    struct Block *next;  /* +0xC */
    u8 pad10[4];
    const s8 *tag;       /* +0x14 */
} Block;

typedef struct { Block *free; Block *used; } Heap;
typedef struct { s32 found, found_bytes, used, used_bytes, total, total_bytes; } Stats;

extern u8 D_003F5A81[];

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

static inline const s8 *find_nocase(const s8 *s, const s8 *pattern)
{
    const s8 *p= pattern;
    s32 a;
    u8 b;

    if (pattern == 0)
        return 0;
    p = pattern;
    while ((a = *s) != 0 && *p != 0) {
        b = *p;
        p = low(*s) == low(*p) ? p + 1 : pattern;
        s++;
        if (*p == 0 && p != pattern)
            return s - (p - pattern);
    }
    return 0;
}

void heap_stats(Heap *heap, const s8 *filter, Stats *out)
{
    s32 total_bytes = 0;
    s32 found_bytes = 0;
    s32 used = 0;
    s32 used_bytes = 0;
    s32 total = 0;
    s32 found = 0;
    Block *f;
    Block *b;

    for (f = heap->free; f != 0; f = f->next) {
        total++;
        total_bytes += f->size;
    }
    for (b = heap->used; b != 0; b = b->next) {
        if (b->tag != 0 && find_nocase(b->tag, filter) != 0) {
            found_bytes += b->size;
            found++;
        }
        used_bytes += b->size;
        used++;
        total++;
        total_bytes += b->size;
    }
    out->total_bytes = total_bytes;
    out->total = total;
    out->found_bytes = found_bytes;
    out->found = found;
    out->used_bytes = used_bytes;
    out->used = used;
}
