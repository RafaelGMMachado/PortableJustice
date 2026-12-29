/* Desenha len glifos de str em (x, y) com a fonte D_003FAAFC: kerning, cor especial para os glifos
   0x5B..0x68 e sprite GS montado aqui ou pela FUN_0014df48. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F73FC, 4");
asm(".extern D_003F73F8, 4");
typedef int s32; typedef unsigned int u32; typedef unsigned short u16; typedef short s16;
typedef signed char s8; typedef unsigned char u8;
typedef unsigned int u64t __attribute__((mode(DI)));

typedef struct { u64t *p; s32 pad4; u64t *tag; } Packet;
typedef struct { u16 code; s16 u0; s16 u1; s16 v0; s16 v1; s16 yoff; s16 advance; s16 kern; } Glyph;
typedef struct { u16 prev; u16 cur; s16 adjust; } Kern;
typedef struct { u16 pad0; u16 height; } Info;
typedef struct {
    s16 count;
    u8 pad2[6];
    Glyph *glyphs;
    Kern *kerns;
    Info *info;
    s16 ascii[256];
} Font;

extern Font *D_003FAAFC;
extern s8 D_003F7374;
extern s32 D_003F7334;
extern s32 D_003F73F8;
extern s32 D_003F73FC;
extern s32 D_003FAAF8;
extern u8 D_003FAAFB;
extern s32 D_003FAB08;
extern Packet D_00572860;
extern s32 FUN_0014f820(void);
extern s32 screen_width(void);
extern s32 FUN_0031c488(void);
extern s32 FUN_00147e10(void);
extern void FUN_0014d788(s32 color, s32 b, s32 keep);
extern void FUN_0014df48(u64t **pkt, s32 half, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1);

/* inline de proposito: impede o cc1 de reassociar a constante */
static inline s32 gs_bias(s32 v) { return v - 0x8000; }
static inline u8 get_alpha(void) { s32 v = D_003F73F8; if (v != -1) return v; return D_003FAAFB; }
static inline u16 glyph_index(Font *f, u16 c)
{
    s32 i;

    if (c == '\n')
        return 0x7FF;
    if (c < 0x100) {
        if (f->ascii[c] < 0)
            return f->ascii['-'];
        return f->ascii[c];
    }
    for (i = 0; i < f->count; i++) {
        if (f->glyphs[i].code == c)
            return i;
    }
    return 0;
}

void text_draw_glyphs(s32 x, s32 y, const u16 *str, s32 len)
{
    s32 prev;
    s32 dy;
    s32 shx;
    s32 shy;
    s32 colored;

    y -= D_003FAAFC->glyphs[33].yoff;
    y -= FUN_0014f820();
    if (y < -100 || y > 800 || len == 0)
        return;
    prev = -1;
    colored = 0;
    if (D_003F7374) {
        x = (x << 5) - gs_bias(screen_width() << 4);
        y = (y << 4) - gs_bias(FUN_0031c488() << 3);
        if (y & 0x10) {
            if (FUN_00147e10() & 1)
                y += 0x10;
            else
                y -= 0x10;
            if (FUN_00147e10() & 1)
                dy = ((s16)D_003FAAFC->info->height >> 1) << 4;
            else
                dy = -4;
        } else {
            dy = (FUN_00147e10() & 1) ? 0 : (((s16)D_003FAAFC->info->height >> 1) << 4) - 4;
        }
        shx = 5;
        shy = 3;
    } else {
        x = (x << 4) - gs_bias((screen_width() >> 1) << 4);
        dy = 0;
        shx = 4;
        shy = 4;
        y = (y << 4) - gs_bias((FUN_0031c488() >> 1) << 4);
    }
    while (*str != 0) {
        s32 g = glyph_index(D_003FAAFC, *str);

        if (g != 0x7FF) {
            if (g <= 0) {
                x += D_003FAAFC->glyphs[0].advance << shx;
            } else {
                Glyph *gl = (Glyph *)(g * sizeof(Glyph) + (__SIZE_TYPE__)D_003FAAFC->glyphs);
                s32 u0 = gl->u0 << 4;
                s32 v0 = gl->v0 << shy;
                s32 u1 = gl->u1 << 4;
                s32 v1 = gl->v1 << shy;
                s32 yo = gl->yoff << shy;
                s32 k = gl->kern;

                if (k >= 0) {
                    s32 i;
                    for (i = k; D_003FAAFC->kerns[i].cur == g; i++) {
                        if (D_003FAAFC->kerns[i].prev == prev) {
                            if (D_003F7374)
                                x += D_003FAAFC->kerns[i].adjust << 4;
                            else
                                x += D_003FAAFC->kerns[i].adjust << 3;
                            break;
                        }
                    }
                }
                if ((u32)(g - 0x5B) < 14) {
                    u8 alpha = get_alpha();
                    FUN_0014d788((alpha << 24) | 0x606060, -1, 1);
                    colored = 1;
                } else if (colored) {
                    colored = 0;
                    FUN_0014d788(D_003FAAF8, D_003F73FC, 0);
                }
                if (D_003F7334) {
                    FUN_0014df48(&D_00572860.p, (s16)D_003FAAFC->info->height, x, y + (yo << 1),
                                 x + ((u1 - u0) << 1), y + ((yo + (v1 - v0)) << 1), u0, v0, u1, v1);
                    x += D_003FAAFC->glyphs[g].advance << 5;
                } else if (D_003F7374) {
                    *D_00572860.p = (u0 + 4) | ((dy + v0 + 4) << 16);
                    *++D_00572860.p = x | ((y + (yo << 1)) << 16);
                    *++D_00572860.p = (u1 + 4) | ((dy + v1 + 4) << 16);
                    *++D_00572860.p = (x + ((u1 - u0) << 1)) | ((y + ((yo + (v1 - v0)) << 1)) << 16);
                    ++D_00572860.p;
                    x += D_003FAAFC->glyphs[g].advance << 5;
                } else {
                    *D_00572860.p = (u0 + 8) | ((v0 + 8) << 16);
                    *++D_00572860.p = x | ((y + yo) << 16);
                    *++D_00572860.p = (u1 + 8) | ((v1 + 8) << 16);
                    *++D_00572860.p = (x + u1 - u0) | ((y + yo + (v1 - v0)) << 16);
                    ++D_00572860.p;
                    x += D_003FAAFC->glyphs[g].advance << 4;
                }
                D_003FAB08++;
            }
        }
        str++;
        prev = g;
        if (--len == 0)
            break;
    }
    if (colored)
        FUN_0014d788(D_003FAAF8, D_003F73FC, 0);
}
