/* Copia o quadro pronto para a tela: efeito de clarão (cor e alfa que voltam a 0x80 aos poucos) e o pacote de
   exibição já montado em D_0055E780. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt {
    u8 *p;      /* 0x0 */
    u64 *tag;   /* 0x4 */
    u64 *gif;   /* 0x8 */
    u32 *vif;   /* 0xC */
} Pkt;

#ifdef __mips__
#define UNCACHED(p) ((u8 *)((__PTRDIFF_TYPE__)(p) | 0x30000000))   /* sem passar pela cache */
#else
#define UNCACHED(p) (p)
#endif

static inline void pkt_ad(Pkt *k, u64 v, u64 r)
{
    ((u64 *)k->p)[0] = v;
    ((u64 *)k->p)[1] = r;
    k->p += 16;
}

static inline void pkt_open(Pkt *k, u8 *buf)
{
    k->p = buf;
    k->tag = (u64 *)k->p;
    ((u64 *)k->p)[1] = 0;
    k->p += 16;
}

static inline void pkt_gif(Pkt *k)
{
    ((u64 *)k->p)[0] = ((u64)0x10000000 << 32 | 0x8000);
    ((u64 *)k->p)[1] = 0xE;
    k->gif = (u64 *)k->p;
    k->p += 16;
}

static inline void pkt_end(Pkt *k)
{
    s64 t;

    *k->tag = ((((u64 *)k->p - k->tag) - 2) >> 1) | 0x10000000;
    t = *k->tag;
    if (((t >> 28) & 7) == 1) {
        *k->tag = (t & ~0x70000000) | 0x60000000;
    } else {
        ((u64 *)k->p)[0] = 0x60000000;
        ((u64 *)k->p)[1] = 0;
        k->tag = 0;
        k->p += 16;
    }
}

asm(".extern D_003F7288, 4");
asm(".extern D_003F72C8, 4");
asm(".extern D_003F72D0, 4");
asm(".extern D_003F72D4, 4");
asm(".extern D_003F72D8, 4");
asm(".extern D_003F72DC, 4");
asm(".extern D_003F72E8, 4");
extern s32 D_003F7288;
extern f32 D_003F72C8;
extern s32 D_003F72D0, D_003F72D4, D_003F72D8, D_003F72DC;
extern void *D_003F72E8;
extern s32 D_003FAA7C, D_003FAA80;
extern void *D_003FAA8C;
extern u32 *D_003FAA98;
extern volatile u32 *D_003FAA9C;
extern u8 *D_003FAAA0;
extern u8 D_0055E780[], D_00560F80[];

extern void display_build_redraw_packet(s32);
extern f32 FUN_00165b00(void);
extern s32 FlushCache(s32);
extern s32 FUN_0034a828(void *, void *);
extern s32 sceGsSyncPath(s32, s32);

static inline s32 clamp80(s32 x) { s32 v = x <= 0x80 ? x : 0x80; return v >= 0 ? v : 0; }
static inline s32 clampFF(s32 x) { s32 v = x <= 0xFF ? x : 0xFF; return v >= 0 ? v : 0; }

static inline s64 gs_bitblt(s32 sbp, s32 dbp) { return sbp | 0xA0000 | ((s64)dbp << 32) | ((s64)0xA << 48); }
static inline s32 gs_dispfb(s32 fb) { return (fb >> 13) | 0xA0000; }

static inline void fade(s32 *v)
{
    if (*v > 0x84)
        *v -= 4;
    else if (*v < 0x7C)
        *v += 4;
    else
        *v = 0x80;
}

void display_copy_to_screen(s32 idx, void *list, s32 flat)
{
    Pkt k;
    s32 a, r, g, b;
    f32 f;

    if (list != D_003F72E8) {
        D_003F72E8 = list;
        display_build_redraw_packet(list != 0);
    }
    a = flat ? 0x80 : D_003F72D0;
    r = flat ? 0x80 : D_003F72D4;
    g = flat ? 0x80 : D_003F72D8;
    b = flat ? 0x80 : D_003F72DC;
    if (D_003F7288 != 0 && a < 0x80) {
        pkt_open(&k, UNCACHED(D_00560F80));
        pkt_gif(&k);
        pkt_ad(&k, gs_bitblt((idx ? D_003FAA7C : D_003FAA80) >> 8, (idx == 0 ? D_003FAA7C : D_003FAA80) >> 8), 0x50);
        pkt_ad(&k, 0, 0x51);
        pkt_ad(&k, ((s64)0xE0 << 32) | 0x280, 0x52);
        pkt_ad(&k, 2, 0x53);
        *k.gif |= (((u64 *)k.p - k.gif) - 2) >> 1;
        pkt_end(&k);
        FUN_0034a828(D_003FAA8C, D_00560F80);
        sceGsSyncPath(0, 0);
    }
    *D_003FAAA0 = clamp80(a);
    D_003F72D0 += 3;
    f = D_003F72C8 * 0.75f;
    f *= 2.0f - FUN_00165b00();
    {
        s32 g2 = clampFF((s32)(g * f * 2.0f));
        s32 r2 = clampFF((s32)(r * f * 2.0f));
        s32 b2 = clampFF((s32)(b * f * 2.0f));
        *D_003FAA98 = r2 | (g2 << 8) | (b2 << 16);
    }
    fade(&D_003F72D4);
    fade(&D_003F72D8);
    fade(&D_003F72DC);
    if (idx)
        *D_003FAA9C = gs_dispfb(D_003FAA80);
    else
        *D_003FAA9C = gs_dispfb(D_003FAA7C);
    FlushCache(0);
    FUN_0034a828(D_003FAA8C, D_0055E780);
    sceGsSyncPath(0, 0);
}
