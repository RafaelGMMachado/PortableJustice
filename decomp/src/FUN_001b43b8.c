/* Carrega o arquivo de efeitos da fase: reloca o cabecalho, le a tabela de pares e registra as texturas animadas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 f0; s32 index; s32 f8[4]; f32 matrix[16]; } Sprite;
typedef struct { s32 w[18]; } Desc;
typedef struct { Desc desc; Sprite sprite; } Slot;

typedef struct { u8 r0, g0, b0, a0, r1, g1, b1, a1; s16 from, to, size; u8 step, mode, tile; } Anim;

typedef struct {
    u8 pad00[0x48];
    s32 w;
    s32 h;
    u8 pad50[2];
    s16 rate;
    u16 pix[1];
} Image;

typedef struct { u8 pad00[0xC]; u32 image; u8 pad10[0x14]; } Frame;
typedef struct { u8 pad00[0x18]; s16 frame; u8 pad1A[2]; } Item;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { u32 data; s32 tex; u8 pad08[0x1C]; s32 flags; u8 pad28[0x14]; } Mat;

typedef struct {
    s32 nmats;
    u32 magic;
    s32 pad08[2];
    s32 rows;
    s32 cols;
    u32 cells;
    s32 nframes;
    u32 frames;
    u32 mats;
    s32 pad28[4];
    u32 f38;
    s32 pad3C[4];
    u32 f4C;
    u8 pad50[2];
    s16 nitems;
    u32 items;
    s32 first;
    s32 last;
    s32 pad60;
    u32 pairs;
    f32 length;
    u32 extra;
    s32 f70;
    s32 pad74;
    u32 base;
    s32 pad7C;
    u32 f80;
} Level;

typedef struct { u8 b[0x44]; } Part;

extern char D_003D5A50[], D_003D5A60[], D_003D5A70[], D_003D5AA0[], D_003D5AB8[], D_003D5AD0[], D_003D5AF0[];
extern char D_003D5B18[], D_003D5B30[], D_003D5B48[], D_003D5B60[], D_003D5B80[], D_003D5B90[];
extern char D_003F8568[];
extern char D_004D5B28[];
extern s32 D_003FB174;
extern Part D_006BD318[];
extern Slot D_006BC910[];

extern void debug_print(s32 level, const char *msg, ...);
extern s32 lib_sprintf(char *out, const char *fmt, ...);
extern void FUN_00176720(char *name, void *dst, s32 size, s32 flags);
extern void FUN_00173278(Part *p);
extern s32 FUN_00191238(void *a, void *b);
extern void FUN_0018b530(Sprite *self, s32 r0, s32 g0, s32 b0, s32 a0, s32 r1, s32 g1, s32 b1, f32 from, f32 to,
                         f32 size, s32 a1, s32 step, s32 mode, s32 tile, s32 flags);
extern double lib_fptodp(f32 v);
extern void sprite_relocate_block(void *p);
extern void FUN_00177648(Level *level);

#define ADDR(p) ((u32)(__SIZE_TYPE__)(p))
#define PTR(T, v) ((T *)(__SIZE_TYPE__)(v))

static inline void tint(u16 *p, s32 n) { s32 i; for (i = 0; i < n; i++) { if (p[i] & 1) { p[i] = (p[i] & 0xF) + 0x7D00; } } }
s32 FUN_001b43b8(Level *lv)
{
    u8 buf[0x5040];
    char name[0x70];
    s32 *p;
    s32 i;
    s32 n2;
    s32 k1, k2, k3, k4;

    debug_print(2, D_003D5A50, lv->magic);
    debug_print(2, D_003D5A60, lv->f70);
    if (lv->magic == 0 && lv->f70 == 0) {
        debug_print(2, D_003D5A70);
    }
    debug_print(2, D_003D5AA0, lv->first, lv->last);
    debug_print(2, D_003D5AB8, lv->nmats);
    if (lv->magic != 0) {
        lv->magic += ADDR(lv);
    }
    lv->mats += ADDR(lv);
    if (lv->cells != 0) {
        lv->cells += ADDR(lv);
        for (k1 = 0; k1 < lv->cols * lv->rows; k1++) {
            PTR(u32, lv->cells)[k1] = PTR(u32, lv->cells)[k1] + ADDR(lv) + lv->base;
        }
    }
    if (lv->frames != 0) {
        lv->frames += ADDR(lv);
        for (k2 = 0; k2 < lv->nframes; k2++) {
            PTR(Frame, lv->frames)[k2].image += ADDR(lv);
        }
    }
    if (lv->f38 != 0) {
        lv->f38 += ADDR(lv);
    }
    if (lv->f4C != 0) {
        lv->f4C += ADDR(lv);
    }
    if (lv->items != 0) {
        lv->items += ADDR(lv);
        for (k3 = 0; k3 < lv->nitems; k3++) {
            Frame *f = &PTR(Frame, lv->frames)[PTR(Item, lv->items)[k3].frame];
            Image *img = PTR(Image, f->image);
            u16 *px = img->pix;
            s32 n;

            tint(px, img->w * img->h);
            PTR(Image, f->image)->rate = 2000;
        }
    }
    p = (s32 *)buf;
    lv->pairs += ADDR(lv);
    while (ADDR(p) & 0x3F) {
        p++;
    }
    lib_sprintf(name, D_003F8568, D_004D5B28);
    FUN_00176720(name, p, 0x5000, 0);
    p++;
    if (*p == 0) {
        debug_print(2, D_003D5AD0);
        D_003FB174 = 0;
    } else {
        debug_print(2, D_003D5AF0);
        for (k4 = 0; k4 < lv->last - lv->first + 1; k4++) {
            PTR(Pair, lv->pairs)[k4].a = 0;
            PTR(Pair, lv->pairs)[k4].b = 0x40;
        }
        while ((u32)(*p + 2) >= 2) {
            PTR(Pair, lv->pairs)[p[0] - lv->first].a = p[1];
            PTR(Pair, lv->pairs)[p[0] - lv->first].b = p[2];
            p += 3;
        }
        D_003FB174 = 0;
    }
    for (n2 = 0; n2 < 16; n2++) {
        FUN_00173278(&D_006BD318[n2]);
        *((s32 *)&D_006BD318[n2] - 1) = 0;
        *((s32 *)&D_006BD318[n2] - 2) = 0;
    }
    debug_print(2, D_003D5B18, lv->f80);
    if (lv->f80 != 0) {
        lv->f80 += ADDR(lv);
    }
    for (i = 0; i < lv->nmats; i++) {
        Mat *m;

        PTR(Mat, lv->mats)[i].data += ADDR(lv);
        m = (Mat *)(i * sizeof(Mat) + (__SIZE_TYPE__)lv->mats);
        if (m->flags & 0x80) {
            continue;
        }
        if (m->flags & 0x4000) {
            Anim *anim = PTR(Anim, m->data);

            if (D_003FB174 < 16) {
                s32 j;

                for (j = 0; j < D_003FB174; j++) {
                    if (FUN_00191238(anim, &D_006BC910[j]) != 0) {
                        break;
                    }
                }
                *&PTR(Mat, lv->mats)[i].tex = j;
                if (j == D_003FB174) {
                    FUN_0018b530(&D_006BC910[j].sprite, anim->r0, anim->g0, anim->b0, anim->a0, anim->r1, anim->g1,
                                 anim->b1, anim->from, anim->to, anim->size, anim->a1, anim->step, anim->mode,
                                 anim->tile, 0);
                    D_006BC910[j].desc = *(Desc *)anim;
                    D_003FB174++;
                }
            }
        } else if (m->flags & 0x8000) {
            m->tex = 0;
        }
    }
    debug_print(2, D_003D5B30, lib_fptodp(lv->length / 12.0f));
    if (lv->length == 0.0f) {
        lv->length = 960.0f;
    }
    debug_print(2, D_003D5B48, lv->extra);
    if (lv->extra != 0) {
        debug_print(2, D_003D5B60);
        lv->extra += ADDR(lv);
        sprite_relocate_block(PTR(void, lv->extra));
    }
    debug_print(2, D_003D5B80, lv->magic);
    if (lv->magic == 0) {
        debug_print(2, D_003D5A70);
    } else if (*PTR(s16, lv->magic) != 0x4567) {
        debug_print(2, D_003D5B90);
    } else {
        lv->magic += 2;
    }
    FUN_00177648(lv);
    return 0;
}
