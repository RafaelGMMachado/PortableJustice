#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F793C, 4");
asm(".extern D_003F7940, 4");
asm(".extern D_003F7968, 2");

typedef struct {
    s16 w;
    s16 h;
} Img;

typedef struct {
    s32 v[5];
} Row5;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
} Obj98;

typedef struct {
    s16 delta;
    s16 pad;
    f32 (*fn)(void *, s32, s32);
} VEntry;

typedef struct {
    u8 pad0[0x20];
    VEntry e;
} VTable;

typedef struct {
    u8 pad0[0x378];
    VTable *vt;
} Actor;

typedef struct {
    s32 id;
    s32 pad;
} Slot;

typedef struct {
    u8 pad0[0x44];
    f32 f44;
    u8 pad48[0x44];
    Slot slot[5];
    u8 padB4[4];
} Player;

extern Player D_006C2D60[2];
extern Obj98 *D_003FBB98;
extern Row5 D_003CEA28;
extern Img *D_003F793C;
extern Img *D_003F7940;
extern u8 D_003F7968[2];
extern u8 D_004C0120[];

extern s32 screen_safe_left(void);
extern s32 FUN_0019c300(s32);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c588(void);
extern s32 FUN_0019c328(s32);
extern s32 FUN_0016a1b0(void);
extern s32 FUN_0016ab90(s32);
extern s32 FUN_0016abc0(s32);
extern s32 FUN_001cd0f0(s32);
extern Actor *FUN_0019f950(s32);
extern s32 FUN_00168180(Img **, Img **, s32, s32, void *);
extern s32 FUN_001aa6d0(Player *, void *);
extern s32 FUN_001116f0(u8 *);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);

static inline void draw(Img *img, s32 x, s32 y, s32 p)
{
    FUN_001b3450(img, x, y, 6, D_003F7968[p] << 24 | 0x808080);
}

void FUN_00168310(s32 p)
{
    s32 left;
    s32 y;
    s32 n;
    s32 i;
    s32 right;
    s32 flag;

    if (p == 0) {
        left = screen_safe_left() + 2;
        right = left + FUN_0019c300(0x5A);
    } else {
        s32 t;
        s32 off;

        right = screen_safe_right() - D_003F7940->w - 2;
        t = screen_safe_right();
        off = FUN_0019c300(0x1A) + 2;
        left = t - D_003F793C->w - off;
    }
    y = FUN_0019c588() - D_003F793C->h;
    if (p == 0) {
        y += FUN_0016ab90(FUN_0016a1b0());
    } else {
        y += FUN_0016abc0(FUN_0016a1b0());
    }
    flag = 0;
    if (D_003FBB98 != 0) {
        flag = D_003FBB98->fC != 0;
    }
    if (flag) {
        y -= 20;
    }
    {
        Row5 x;

        {
            Row5 t;

            s32 z = left + FUN_0019c300(0x37);
            do { i = 0; t.v[0] = z; } while (0);
            t.v[1] = left + FUN_0019c300(0x65);
            t.v[2] = left + FUN_0019c300(0x37);
            t.v[3] = left + FUN_0019c300(0xA);
            t.v[4] = right + FUN_0019c300(0x25);
            x = t;
        }
        {
        Row5 w = D_003CEA28;

        n = FUN_001cd0f0(p);
        if (n > 0) {
            for (; i < n; i++) {
            Actor *a = FUN_0019f950(D_006C2D60[p].slot[i].id);

            if (a != 0) {
                Img *img1 = 0;
                Img *img2 = 0;
                void *body = (u8 *)a + 0x100;

                if (FUN_00168180(&img1, &img2, p, n, body) != 0) {
                    s32 v = FUN_001aa6d0(&D_006C2D60[p], body);

                    if (v > 0) {
                        Img *img;

                        if (FUN_001116f0(D_004C0120) != 0) {
                            img = img1;
                            draw(img, x.v[i], y + FUN_0019c328(w.v[i]), p);
                        } else if (D_006C2D60[p].f44 < a->vt->e.fn((u8 *)a + a->vt->e.delta, v, p)) {
                            img = img2;
                            if (img != 0) {
                                draw(img, x.v[i], y + FUN_0019c328(w.v[i]), p);
                            }
                        } else {
                            img = img1;
                            draw(img, x.v[i], y + FUN_0019c328(w.v[i]), p);
                        }
                    }
                }
            }
            }
        }
        draw(D_003F793C, left, y, p);
        if (n >= 5) {
            draw(D_003F7940, right, y, p);
        }
        }
    }
}
