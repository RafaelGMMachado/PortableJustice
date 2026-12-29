/* Carrega os blocos de textura que ficam sempre na memoria e converte os sprites deles. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Sprite { char p[0x40]; } Sprite;

typedef struct Block {
    s32 count;
    char p4[0x3C];
    Sprite spr[1];  /* 0x40 */
} Block;

typedef struct Ent { s32 off; s32 size; } Ent;

typedef struct World {
    char p0[0x58];
    s32 first;      /* 0x58 */
    s32 last;       /* 0x5C */
    s32 blocks;     /* 0x60 */
    Ent *ent;       /* 0x64 */
} World;

typedef struct Fixed { s32 id; Block *data; } Fixed;

extern World *D_003F7368;
extern s32 D_003FB134;
extern Fixed D_006BC210[];
extern s8 D_006A6800[];
extern Block *D_006B0440[];
extern char D_003D5728[], D_004D5B28[], D_003F8498[];

extern void *FUN_0017b478(s32, const char *);
extern s32 lib_sprintf(char *, const char *, ...);
extern void FUN_00176720(char *, void *, s32, s32);
extern void sprite_relocate(World *, Sprite *, const u8 *, void *);

static inline u8 *map_init(u8 *p)
{
    u8 *start = p;
    s32 j = 255;

    p += j;
    do {
        *p-- = j--;
    } while (j >= 0);
    return start;
}

static inline void convert(Block *b, const u8 *map)
{
    s32 k;
    s32 n = b->count;
    Sprite *s = b->spr;

    for (k = 0; k < n; k++)
        sprite_relocate(D_003F7368, &s[k], map, b);
}

void world_textures_load_permanent(void)
{
    char name[0x70];
    u8 map[0x100];
    s32 i;

    for (i = 0; i < D_003FB134; i++) {
        s32 id = D_006BC210[i].id;
        s32 size = D_003F7368->ent[id - D_003F7368->first].size;
        Block *b;

        size = (size + 0x7FF) & ~0x7FF;
        b = FUN_0017b478(size, D_003D5728);
        D_006A6800[id] = i + 9;
        D_006BC210[i].data = b;
        D_006B0440[i + 9] = b;
        lib_sprintf(name, D_003F8498, D_004D5B28);
        FUN_00176720(name, b, size, D_003F7368->ent[id - D_003F7368->first].off);
        convert(b, map_init(map));
    }
}
