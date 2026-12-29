/* Converte em ponteiros os deslocamentos de um sprite recem-carregado (bloco | posicao) e calcula o
   tamanho do pacote de desenho. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Rect { s8 x0, y0, x1, y1; } Rect;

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

static inline void reloc(Rel *r, const u8 *map, u8 *base)
{
    s32 v = r->off;

    v = (map[v >> 17] << 17) + (v & 0x1FFFF);
    r->ptr = base + v;
}

static inline void reloc2(Rel *r, const u8 *map, u8 *base)
{
    s32 v = r->off;
    const u8 *m = map + (v >> 17);

    v &= 0x1FFFF;
    r->ptr = base + ((*m << 17) + v);
}

void sprite_relocate(void *self, FSprite *s, const u8 *map, u8 *base)
{
    Rel *p;
    s32 size;

    if (s->frame)
        return;
    s->magic = 0xA7FB;
    s->frame = -1;
    reloc(&s->data, map, base);
    if (s->flags & 0x100) {
        p = s->data.rel;
        reloc(p, map, base);
        p++;
        size = 0x48;
        while (*(s8 *)p != -1) {
            Rect *r = (Rect *)p;
            s32 x0 = r->x0;
            s32 x1 = r->x1;
            s32 y0 = r->y0;
            s32 y1 = r->y1;
            s32 w = (x1 - x0 + 1) * 8, h = y1 - y0 + 1;
            s32 x, y;

            p++;
            size += 6 + h * w * 2;
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    reloc2(p, map, base);
                    p++;
                }
            }
        }
        s->size = size;
    }
}
