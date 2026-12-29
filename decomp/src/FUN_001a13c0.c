/* FUN_001a13c0: sorteia, entre as entradas cujo nome comeca pelo prefixo dado, uma e a toca. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry {
    char name[0x3C];
    s32 rate;       /* 0x3C */
    s32 bytes;      /* 0x40 */
    s32 a5;         /* 0x44 */
    s16 a6;         /* 0x48 */
    s16 pad;
    s32 a7;         /* 0x4C */
} Entry;

typedef struct Seed { u32 s; } Seed;

extern Seed D_003F7278;
extern const char D_003D3068[], D_003D3090[], D_003D3128[];

extern s32 lib_strlen(const char *);
extern s32 lib_strncmp(const char *, const char *, u32);
extern void debug_print(s32, const char *, ...);
extern void FUN_001a1668(s32, char *, s32, s32, s32, s32, s32, s32);

static inline s32 rnd(void) {
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

void FUN_001a13c0(Entry *tab, char *who, s32 n, const char *prefix, s32 id) {
    s32 len;
    s32 count;
    s32 i;
    s32 found;
    s32 r;
    Entry *e;

    found = -1;
    count = 0;
    len = lib_strlen(prefix);
    for (i = 0; tab[i].name[0]; i++) {
        if (lib_strncmp(prefix, tab[i].name, len) == 0)
            count++;
    }
    if (count == 0) {
        debug_print(8, D_003D3128, prefix, who, i);
        return;
    }
    r = rnd() % count;
    for (i = 0; tab[i].name[0]; i++) {
        if (lib_strncmp(prefix, tab[i].name, len) == 0) {
            if (r-- <= 0) {
                found = i;
                break;
            }
        }
    }
    e = &tab[found];
    debug_print(8, D_003D3068, e);
    if (!e->rate) {
        debug_print(8, D_003D3090);
        return;
    }
    FUN_001a1668(n, who, id, e->bytes, e->rate, e->a5, e->a6, e->a7);
}
