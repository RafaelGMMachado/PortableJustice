/* Troca de blocos de textura do mundo: escolhe o bloco mais perto da camera que ainda falta, abre espaco
   nos que nao estao em uso e vai lendo o arquivo em pedacos de 128 KB. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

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
    f32 cell;       /* 0x68 */
    char p6C[0x10];
    u8 *base;       /* 0x7C */
} World;

typedef struct Node { void *owner; struct Node *next; } Node;

asm(".extern D_003F848C, 4");
asm(".extern D_003F8490, 4");
asm(".extern D_003F849F, 1");
asm(".extern D_003F8450, 1");
extern World *D_003F7368;
extern V3 D_006BC900;
extern struct { s32 v; } D_003F848C;  /* quantos blocos vao sair */
extern s32 D_003F8490;          /* pedacos ja pedidos */
extern s8 D_003F849F;           /* o arquivo existe */
extern s8 D_003F8450;           /* falta carregar algum */
extern s8 D_003FB12C;           /* estado */
extern s8 D_003FB12D;           /* lugar que vai receber o bloco */
extern s8 D_003FB12E;           /* leitura pronta */
extern s16 D_003FB130;          /* bloco pedido */
extern s32 D_003FB110;
extern void *volatile D_003FB120;
extern volatile s32 D_003FB124;
extern volatile s32 D_003FB128;
extern s32 D_006B7740[17];
extern u8 D_006B6DC0[17][128];
extern s8 D_006B7640[256];
extern s8 D_006A6800[];
extern Block *D_006B0440[];
extern s8 D_006BC200[];
extern Node D_006B45C0[0x500];
extern char D_003F8498[], D_004D5B28[];

extern f32 lib_floorf(f32);
extern void *lib_memset(void *, s32, s32);
extern s32 FUN_001767c8(void);
extern s32 FUN_001767f0(void);
extern void FUN_00176508(void);
extern s32 TerminateThread(s32);
extern void FUN_0034f220(s32, void *);
extern s32 lib_sprintf(char *, const char *, ...);
extern void disc_stream_seek(const char *, s32);
extern void disc_stream_read_async(u8 *, s8 *, s32);
extern void FUN_0017b348(void *, s32);
extern void sprite_relocate(World *, Sprite *, const u8 *, u8 *);
extern void FUN_001b3560(Sprite *);

/* Distancia ao quadrado da camera ate o centro do vizinho i. O original usa a coluna central (tx) nos dois
   eixos. */
static inline f32 cell_dist2(s32 i, s32 tx, V3 *pos)
{
    if (i < 9) {
        s32 cx = tx + i % 3 - 51;
        s32 cy = tx + i / 3 - 51;
        f32 dx = ((f32)cx + 0.5f) * D_003F7368->cell - pos->x;
        f32 dy = ((f32)cy + 0.5f) * D_003F7368->cell - pos->y;

        return dx * dx + dy * dy;
    }
    return 0.0f;
}

static inline s32 imin(s32 a, s32 b) { return a < b ? a : b; }
static inline s32 pages(s32 n) { return (n + 0x1FFFF) >> 17; }

static inline void clear_from(s32 slot, s32 k)
{
    for (; k < 128; k++)
        D_006B6DC0[slot][k] = 0xFF;
}

void world_textures_stream(s32 only)
{
    V3 pos;
    s32 ids[9];
    s8 used[9];
    char name[0x50];

    if (D_003F7368 == 0)
        return;
    pos = D_006BC900;
    switch (D_003FB12C) {
    case 0: {
        s32 tx = (s32)lib_floorf(pos.x / D_003F7368->cell) + 50;
        s32 ty = (s32)lib_floorf(pos.y / D_003F7368->cell) + 50;
        s32 best;
        f32 bestDist;

        if (only == -1) {
            s32 i, j;

            for (i = 0; i < 3; i++)
                for (j = 0; j < 3; j++)
                    ids[i * 3 + j] = tx + j + (ty + i) * 100 - 101;
        } else {
            lib_memset(ids, 0, sizeof(ids));
            ids[0] = only;
        }
        lib_memset(used, 0, sizeof(used));
        {
            s32 i, j;

            for (i = 0; i < 9; i++) {
                if (D_006B7740[i] == -1)
                    continue;
                for (j = 0; j < 9 && D_006B7740[i] != ids[j]; j++)
                    ;
                if (j < 9)
                    used[i] = 1;
            }
        }
        best = -1;
        bestDist = 1e10f;
        {
            s32 i, j;

            for (i = 0; i < 9; i++) {
                s32 id = ids[i];

                for (j = 0; j < 9 && id != D_006B7740[j]; j++)
                    ;
                if (j >= 9 && id >= D_003F7368->first && id <= D_003F7368->last
                        && D_003F7368->ent[id - D_003F7368->first].size != 0) {
                    f32 d = cell_dist2(i, tx, &pos);

                    if (d < bestDist) {
                        bestDist = d;
                        best = id;
                    }
                }
            }
        }
        if (best != -1)
            D_003F8450 = 1;
        else
            D_003F8450 = 0;
        if (FUN_001767c8())
            break;
        if (best != -1) {
            s32 size = D_003F7368->ent[best - D_003F7368->first].size;
            s32 n, need;
            s32 i, j, k;

            D_003F848C.v = 0;
            n = 0;
            for (k = 0; k < D_003F7368->blocks; k++) {
                if (!D_006B7640[k])
                    n++;
            }
            D_003FB12D = -1;
            need = pages(size);
            do {
                s32 id;

                for (j = 0; j < 9 && used[j]; j++)
                    ;
                if (j == 9)
                    return;
                used[j] = 1;
                id = D_006B7740[j];
                if (id != -1 && D_006A6800[id] != -1) {
                    D_006A6800[id] = -1;
                    D_006BC200[D_003F848C.v++] = j;
                    n += pages(D_003F7368->ent[id - D_003F7368->first].size);
                }
                D_003FB12D = j;
            } while (n < need || D_003FB12D == -1);
            if (D_003FB120) {
                for (i = 0; i < 0x500; i++) {
                    if (D_006B45C0[i].owner == D_003FB120)
                        D_006B45C0[i].owner = 0;
                }
                D_003FB120 = 0;
                TerminateThread(D_003FB110);
                FUN_0034f220(D_003FB110, 0);
            }
            D_003FB124 = D_003FB128 = 0;
            D_003FB130 = best;
            D_003FB12C = 3;
            lib_sprintf(name, D_003F8498, D_004D5B28);
            if (D_003F7368->ent[best - D_003F7368->first].off) {
                D_003F849F = 1;
                disc_stream_seek(name, D_003F7368->ent[best - D_003F7368->first].off);
            } else {
                D_003F849F = 0;
            }
            D_003F8450 = 1;
        } else {
            D_003F8450 = 0;
        }
        break;
    }
    case 1: {
        s32 total, left;

        if (D_003FB12E == 0 || FUN_001767f0())
            break;
        total = D_003F7368->ent[D_003FB130 - D_003F7368->first].size;
        total = (total + 0x7FF) & ~0x7FF;
        left = total - (D_003F8490 << 17);
        if (left <= 0) {
            if (D_003F849F)
                FUN_00176508();
            D_006B0440[D_003FB12D] = (Block *)(D_003F7368->base + (D_006B6DC0[D_003FB12D][0] << 17));
            clear_from(D_003FB12D, D_003F8490);
            D_003FB12C = 0;
            D_003FB12E = 0;
            if (D_003F849F) {
                Block *b = D_006B0440[D_003FB12D];
                s32 n = b->count;
                Sprite *s;
                s32 k;

                if (n > 16000)
                    FUN_0017b348(b, 0x400);
                s = b->spr;
                for (k = 0; k < n; k++)
                    sprite_relocate(D_003F7368, &s[k], D_006B6DC0[D_003FB12D], D_003F7368->base);
            } else {
                D_006B0440[D_003FB12D]->count = 0;
            }
            D_006A6800[D_003FB130] = D_003FB12D;
            D_006B7740[D_003FB12D] = D_003FB130;
        } else {
            s32 k = 0;
            s32 sz;

            while (D_006B7640[k])
                k++;
            sz = imin(0x20000, left);
            if (D_003F849F)
                disc_stream_read_async(D_003F7368->base + (k << 17), &D_003FB12E, sz);
            D_006B7640[k] = 1;
            D_006B6DC0[D_003FB12D][D_003F8490++] = k;
        }
        break;
    }
    case 2: {
        s32 i;

        for (i = 0; i < D_003F848C.v; i++) {
            s32 slot = D_006BC200[i];
            Block *b = D_006B0440[slot];
            s32 n = b->count;
            Sprite *s = b->spr;
            s32 k, j;

            for (k = 0; k < n; k++)
                FUN_001b3560(&s[k]);
            for (j = 0; D_006B6DC0[slot][j] != 0xFF; j++)
                D_006B7640[D_006B6DC0[slot][j]] = 0;
            D_006B0440[slot] = 0;
            D_006B7740[slot] = -1;
        }
        D_003F848C.v = 0;
        D_003F8490 = 0;
        D_003FB12E = 1;
        D_003FB12C--;
        break;
    }
    case 3:
        D_003FB12C--;
        break;
    }
}
