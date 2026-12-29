#include "../include/function_names.h"
#include "../include/common.h"
typedef unsigned short wc;

struct Xf { float v[4]; float x, y; float w[2]; };
struct Sub { char d[0x18]; };
struct Obj {
    char pad0[0x18];
    float x18, x1c, x20, x24;
    int x28;
    char pad2c[8];
    float x34;
    char pad38[8];
    struct Sub sub;
    union {
        u64 all;
        struct {
            u32 flags;
            u16 x5c;
            char pad5e[2];
        } s;
    } u58;
    signed char b60, b61;
    u8 x62;
    char pad63[9];
    int x6c;
    int x70;
    float x74, x78, x7c;
    s64 x80, x88;
    char pad90[8];
    char *narrow;
    void *p9c;
    wc *text;
};

extern void *D_003F7580;
extern void *D_003F7584;
extern void *D_003F7588;

extern int screen_width(void);
extern int FUN_0031c488(void);
extern int screen_scale_x(float);
extern int FUN_0019c088(float);
extern float FUN_0019c1f0(float);
extern float FUN_0019c268(float);
extern void FUN_00329640(struct Xf *);
extern void FUN_003297d0(struct Xf *, const void *);
#ifdef __mips__
extern void FUN_003296c0(struct Xf *, const void *, const struct Xf *);
#else
/* no PC vale o retorno por valor da definição */
typedef struct { float m[6]; } Matrix23;
extern Matrix23 FUN_003296c0(const void *, const void *);
#define FUN_003296c0(out, a, b) (*(Matrix23 *)(out) = FUN_003296c0(a, b))
#endif
extern u64 FUN_003280d8(void *, s64 *, int);
#ifdef __mips__
extern void text_batch_begin(void *, int, int);
#else
/* A chamada omite o quarto argumento: o console usa o que sobrou em $a3, que é a transparência (n). */
extern void text_batch_begin(void *, int, int, int);
#define FUN_0014d520(font, kind, color) FUN_0014d520(font, kind, color, n)
#endif
extern void text_set_clip(int, int, int, int);
extern void text_batch_end(void);
extern wc *FUN_00148788(wc *, int);
extern int FUN_00148758(const wc *);
extern char *lib_strchr(const char *, int);
extern int lib_strlen(const char *);
extern int FUN_0014f2e8(int, int, const wc *, int, int, int, int);
extern int FUN_0014f120(int, int, const wc *, int, int, int, int);
extern int FUN_0014eaa0(int, int, const wc *, int, int, int, int);
extern int FUN_0014f668(int, int, const char *, int, int, int, int);
extern int FUN_0014f4b0(int, int, const char *, int, int, int, int);
extern int FUN_0014ed48(int, int, const char *, int, int, int, int);
extern void FUN_0014f040(int, int, const wc *, int);
extern void FUN_0014f0b0(int, int, const wc *, int);
extern void FUN_0014e6b8(int, int, const wc *, int);
extern void text_draw_right(int, int, const char *, int);
extern void text_draw_centered(int, int, const char *, int);
extern void text_draw_ascii(int, int, const char *, int);

void FUN_0033ebb0(struct Obj *o, const void *parent, void *colors)
{
    if (!(o->narrow && *o->narrow) && !(o->text && *o->text))
        return;
    {
        int x0 = 0;
        int sw = screen_width();
        int y0 = 0;
        int sh = FUN_0031c488();
        int x1 = sw;
        int y1 = sh;

        if (o->x28) {
            x0 = screen_scale_x(o->x18);
            x1 = screen_scale_x(o->x1c);
            y0 = FUN_0019c088(o->x20);
            y1 = FUN_0019c088(o->x24);
            if (y0 < 0 || sh < y0 || y1 < 0 || sh < y1 || x0 < 0 || sw < x0 || x1 < 0 || sw < x1)
                return;
        }
        {
            float h = 24.0f;
            struct Xf a;
            struct Xf b;
            int step;
            u64 c;
            int color;
            int red, green, blue;
            int n; /* alfa da cor e, no fim, o comprimento do texto */
            float total;

            FUN_00329640(&a);
            FUN_00329640(&b);
            if (o->u58.s.x5c != 0x1A4)
                h = o->x74;
            step = FUN_0019c088(h);
            FUN_003297d0(&b, &o->sub);
            if (o->x62 == 1)
                b.x += o->x34;
            else if (o->x62 == 2)
                b.x += o->x34 * 0.5f;
            b.y *= 100.0f;
            if (o->b60)
                b.y += o->b60 * h;
            b.y += o->b61;
            {
                struct Xf m;

                FUN_003296c0(&m, parent, &b);
                FUN_003297d0(&a, &m);
            }
            a.y = FUN_0019c268(a.y);
            if (y1 < a.y)
                return;
            if (0.0f < o->x7c && a.y + o->x7c < y0)
                return;
            a.x = FUN_0019c1f0(a.x);
            c = FUN_003280d8(colors, &o->x88, 1);
            red = (int)((c & 0xFF) >> 1);
            green = (int)((c >> 9) & 0x7F);
            blue = (int)((c >> 17) & 0x7F);
            n = (int)((c >> 25) & 0x7F);
            color = red | (green << 8) | (blue << 16) | (n << 24);
            if (o->u58.s.x5c == 0x12C)
                text_batch_begin(D_003F7588, 5, color);
            else if (o->u58.s.x5c == 0x140)
                text_batch_begin(D_003F7584, 5, color);
            else
                text_batch_begin(D_003F7580, 5, color);
            if (o->x28)
                text_set_clip(x0, y0, x1, y1);
            total = 0.0f;
            if (o->u58.all & 0x60) {
                if (o->text) {
                    wc *nl = FUN_00148788(o->text, 0xA);

            if (nl) {
                wc *line = o->text;

                while (line) {
                    if (nl)
                        *nl = 0;
                    if (FUN_00148758(line) > 0) {
                        int r;

                        if (o->x62 == 1)
                            r = FUN_0014f2e8((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        else if (o->x62 == 2)
                            r = FUN_0014f120((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        else
                            r = FUN_0014eaa0((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        a.y += r;
                        total += r;
                    } else {
                        a.y += step;
                        total += step;
                    }
                    if (!nl)
                        break;
                    *nl = 0xA;
                    line = nl + 1;
                    if (!line)
                        break;
                    nl = FUN_00148788(line, 0xA);
                }
            } else {
                if (o->x62 == 1)
                    total = FUN_0014f2e8((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, o->x6c, y0, y1, step);
                else if (o->x62 == 2)
                    total = FUN_0014f120((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, o->x6c, y0, y1, step);
                else
                    total = FUN_0014eaa0((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, o->x6c, y0, y1, step);
            }
                } else if (o->narrow) {
                    char *nl = lib_strchr(o->narrow, 0xA);

            if (nl) {
                char *line = o->narrow;

                while (line) {
                    if (nl)
                        *nl = 0;
                    if (lib_strlen(line) > 0) {
                        int r;

                        if (o->x62 == 1)
                            r = FUN_0014f668((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        else if (o->x62 == 2)
                            r = FUN_0014f4b0((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        else
                            r = FUN_0014ed48((int)(a.x + 0.5f), (int)(a.y + 0.5f), line, o->x6c, y0, y1, step);
                        a.y += r;
                        total += r;
                    } else {
                        a.y += step;
                        total += step;
                    }
                    if (!nl)
                        break;
                    *nl = 0xA;
                    line = nl + 1;
                    if (!line)
                        break;
                    nl = lib_strchr(line, 0xA);
                }
            } else {
                if (o->x62 == 1)
                    total = FUN_0014f668((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, o->x6c, y0, y1, step);
                else if (o->x62 == 2)
                    total = FUN_0014f4b0((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, o->x6c, y0, y1, step);
                else
                    total = FUN_0014ed48((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, o->x6c, y0, y1, step);
            }
                }
                if (o->x7c < 0.0f)
                    o->x7c = total;
            } else {
                if (o->text) {
                    n = FUN_00148758(o->text);

            if (o->x62 == 1)
                FUN_0014f040((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, n);
            else if (o->x62 == 2)
                FUN_0014f0b0((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, n);
            else
                FUN_0014e6b8((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->text, n);
                } else if (o->narrow) {
                    n = lib_strlen(o->narrow);

            if (o->x62 == 1)
                text_draw_right((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, n);
            else if (o->x62 == 2)
                text_draw_centered((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, n);
            else
                text_draw_ascii((int)(a.x + 0.5f), (int)(a.y + 0.5f), o->narrow, n);
                }
            }
            text_batch_end();
        }
    }
}
