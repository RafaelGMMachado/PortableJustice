/* Reloca os ponteiros de um sprite carregado num bloco so e calcula o tamanho do pacote de desenho.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Rect { s8 x0, y0, x1, y1; } Rect;

typedef union Rel { s32 off; u8 *ptr; union Rel *rel; } Rel;

typedef struct FSprite {
    s16 width;      /* 0x00 */
    s16 height;     /* 0x02 */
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

extern char D_003D5640[];
extern void debug_print(s32, const char *, ...);

static inline void reloc(Rel *r, u8 *base)
{
    r->ptr = (u8 *)(r->off + (__PTRDIFF_TYPE__)base);
}

s32 sprite_relocate_block(FSprite *s)
{
    Rel *p;
    s32 size;

    if (s->frame)
        return 0;
    s->frame = -1;
    s->magic = 0xA7FB;
    reloc(&s->data, (u8 *)s);
    debug_print(0x100000, D_003D5640, s->width, s->height);
    size = 0x48;
    if (s->flags & 0x100) {
        p = s->data.rel;
        reloc(p, (u8 *)s);
        p++;
        while (*(s8 *)p != -1) {
            Rect *r = (Rect *)p;
            s8 x0 = r->x0;
            s32 x1 = r->x1;
            s32 y0 = r->y0;
            s32 y1 = r->y1;
            s32 w = (x1 - x0 + 1) * 8, h = y1 - y0 + 1;
            s32 x, y;

            p++;
            size += 6 + h * w * 2;
            for (y = y0; y <= y1; y++) {
                for (x = x0; x <= x1; x++) {
                    reloc(p, (u8 *)s);
                    p++;
                }
            }
        }
        s->size = size;
    }
    return 0;
}
