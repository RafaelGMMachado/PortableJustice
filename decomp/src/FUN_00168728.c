/* HUD de um jogador (nomes sao hipoteses): retrato, anel de recarga, barras de vida e energia, pontos e avisos. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct Img { s16 w; s16 h; } Img;

typedef struct Actor {
    char p0[0x3CC];
    s32 boost;          /* 0x3CC */
    char p3d0[8];
    s16 extra;          /* 0x3D8 */
} Actor;

typedef struct Player {
    void *obj;          /* 0x00 */
    char p4[2];
    s8 points;          /* 0x06 */
    s8 flash;           /* 0x07 */
    s8 flashW;          /* 0x08 */
    char p9[3];
    f32 life;           /* 0x0C */
    f32 lifeMax;        /* 0x10 */
    f32 reserve;        /* 0x14 */
    char p18[0x2C];
    f32 energy;         /* 0x44 */
    f32 energyMax;      /* 0x48 */
    char p4c[0x20];
    Actor *actor;       /* 0x6C */
    char p70[0x48];
} Player;

typedef struct Input {
    char p0[0xC];
    u32 buttons;        /* 0x0C */
} Input;

extern s32 D_003F7870;
asm(".extern D_003F78BF, 1");
extern s8 D_003F78BF;
extern s32 D_003F7884;
asm(".extern D_003FABF8, 4");
extern void *D_003FABF8;
asm(".extern D_003F7D52, 1");
extern s8 D_003F7D52;
extern Player D_006C2D60[];
asm(".extern D_003FAA68, 4");
extern u8 *D_003FAA68;
extern u8 *D_003FAA64;
extern s32 D_003F7318;
asm(".extern D_003F7920, 8");
extern Img *D_003F7920[2];
extern Img *D_003F7924;
asm(".extern D_003F78EC, 4");
extern Img *D_003F78EC;
extern s32 D_003FAD60;
extern Img *D_003A5598[];
asm(".extern D_003F7930, 4");
extern s16 D_003F7930[2];
asm(".extern D_003F7938, 4");
extern s16 D_003F7938[2];
asm(".extern D_003F7958, 8");
extern Img *D_003F7958[2];
extern s32 D_003FACB8[2];
asm(".extern D_003F78D8, 4");
extern Img *D_003F78D8;
asm(".extern D_003F78DC, 4");
extern Img *D_003F78DC;
asm(".extern D_003F78E0, 4");
extern Img *D_003F78E0;
asm(".extern D_003F78E4, 4");
extern Img *D_003F78E4;
asm(".extern D_003F78E8, 4");
extern Img *D_003F78E8;
extern s32 D_003F736C;
extern s32 D_003FABF0;
asm(".extern D_003F78F0, 8");
extern Img *D_003F78F0[2];
asm(".extern D_003F7978, 8");
extern s32 D_003F7978[2];
asm(".extern D_003F7968, 2");
extern u8 D_003F7968[2];

extern s32 FUN_0019a250(void);
extern s32 FUN_0010a8b0(void *);
extern s32 FUN_00181658(s32);
extern s32 player_is_present(s32);
extern s32 FUN_0019c4d0(void);
extern s32 screen_safe_left(void);
extern s32 screen_safe_right(void);
extern f32 FUN_001abcf0(void *);
extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern void FUN_001afa90(Img *, f32, f32, f32, f32, f32, s32, u32);
extern signed char player_pad_index(s32);
extern s32 FUN_001ccca8(s32);
extern s32 FUN_001cd4d0(s32);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);
extern void FUN_001b3470(Img *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32);
extern s32 actor_get_flags(void *);
extern s32 game_is_paused(void);
extern Input *pad_input(s32);
extern void FUN_001682c8(s32);
extern void FUN_001682e8(s32);
extern void FUN_00168310(s32, s32);
extern void FUN_00168248(s32);

static inline u32 pack(s32 r, s32 g, s32 b)
{
    return r | g << 8 | b << 16 | 0x80000000;
}

void FUN_00168728(s32 player)
{
    Player *p;
    u32 color;
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 other;
    Player *tbl;

    if (D_003F7870 != 0)
        return;
    if (D_003F78BF != 0)
        return;
    if (FUN_0019a250() != 0)
        return;
    if (D_003F7884 != 0)
        return;
    if (FUN_0010a8b0(D_003FABF8) != 0)
        return;
    if (FUN_00181658(player) == 0)
        return;
    /* O jogo le D_003F7D52 e nao usa o valor: os dois bracos sao iguais. Os asm vazios ficam na mesma linha para o
       cc1 so junta-los depois da alocacao de registradores. */
    if (player_is_present(player) != 0 && D_003F7D52 != 0) { __asm__("" ::: "memory"); } else { __asm__("" ::: "memory"); }
    p = &D_006C2D60[player];
    if (p->actor == 0)
        return;
    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8)
        return;
    color = 0x80202020;
    if (p->life > 0.0f)
        color = 0x80808080;
    y = FUN_0019c4d0();
    if (player == 0)
        x = screen_safe_left();
    else
        x = screen_safe_right() - D_003F7920[player]->w;
    if (D_003F78EC != 0 && p->life > 0.0f) {
        n = EE_INT(FUN_001abcf0(p->obj) * 45.0f);
        if (n > 45)
            n = 45;
        for (i = 0; i < n; i++) {
            f32 rx = x + FUN_0019c300(player == 0 ? 0x22 : 0x8D);
            f32 ry = y + FUN_0019c328(0x22);

            FUN_001afa90(D_003F78EC, rx, ry, i * 8, 1.0f, 50.0f, 6, color);
        }
    }
    tbl = D_006C2D60; /* usado so no fim; neste ponto deixa o %hi do comeco em s2 */
    if (D_003FAD60 != 0) {
        s32 who = player_pad_index(player ^ 1);

        if (FUN_001ccca8(who) != 0) {
            s32 ix;
            s32 iy;
            Img **img;

            if (who == 0)
                ix = screen_safe_left();
            else
                ix = screen_safe_right() - D_003F7924->w;
            iy = FUN_0019c4d0();
            img = &D_003A5598[FUN_001cd4d0(who)];
            FUN_001b3450(*img, ix + FUN_0019c300(who == 0 ? 0x35 : 0x61), iy + FUN_0019c328(4), 6, color);
            D_003FAD60 = 0;
        }
    }
    if (p->life > 0.0f && p->life < p->lifeMax * 0.3f) {
        s32 v = D_003F7930[player];

        color = pack(0x80, v, v);
        D_003F7930[player] += D_003F7938[player];
        if (D_003F7930[player] > 0x80) {
            D_003F7930[player] = 0x80;
            D_003F7938[player] = -D_003F7938[player];
        } else if (D_003F7930[player] < 0x20) {
            D_003F7930[player] = 0x20;
            D_003F7938[player] = -D_003F7938[player];
        }
    }
    {
        Img **s = &D_003F7958[player];
        s32 ix = x + FUN_0019c300(player == 0 ? 0xB : 0x76);

        FUN_001b3450(*s, ix, y + FUN_0019c328(0xC), 6, color);
    }
    if (p->life > 0.0f) {
        f32 ratio = EE_DIV(p->life, p->lifeMax);
        s32 level = 0x80;
        f32 w;
        f32 h;
        s32 bx;
        s32 by;
        s32 y1;

        if (D_003FACB8[player] & 1) {
            level = 0xFF;
            D_003FACB8[player] &= ~1;
        }
        w = D_003F78D8->w;
        h = D_003F78D8->h;
        bx = x + FUN_0019c300(player == 0 ? 0x4B : 8);
        by = y + FUN_0019c328(9);
        y1 = by + (s32) h;
        FUN_001b3470(D_003F78D8, bx, by, 6, level | level << 8 | level << 16 | 0x80000000, bx, by, bx + EE_INT(ratio * w), y1, 0, 0);
        w = D_003F78E0->w;
        h = D_003F78E0->h;
        bx = x + FUN_0019c300(player == 0 ? 0x4B : 8);
        by = y + FUN_0019c328(0x13);
        y1 = by + (s32) h;
        FUN_001b3470(D_003F78E0, bx, by, 6, 0x80808080, bx, by, bx + EE_INT(EE_DIV(p->energy, p->energyMax) * w), y1, 0, 0);
        if (p->points > 0) {
            bx = x + FUN_0019c300(player == 0 ? 0x41 : 0xE);
            by = y + FUN_0019c328(0x1C);
            y1 = by + D_003F78E4->h;
            if (p->actor->boost != 0) {
                if (D_003F736C & 4)
                    FUN_001b3470(D_003F78E8, bx, by, 6, 0x80808080, bx, by, bx + (s32) ((f32) (D_003F78E4->w * p->points) * 0.01f), y1, 0, 0);
            } else {
                if (p->flash != 0) {
                    if (D_003F736C & 4)
                        FUN_001b3470(D_003F78E4, bx, by, 6, 0x80C0C0C0, bx, by, bx + FUN_0019c300(p->flashW), y1, 0, 0);
                    p->flash--;
                }
                FUN_001b3470(D_003F78E4, bx, by, 6, 0x80808080, bx, by, bx + (s32) ((f32) (D_003F78E4->w * p->points) * 0.01f), y1, 0, 0);
            }
        }
    }
    if (p->life < p->reserve && p->actor != 0 && p->actor->extra > 0) {
        f32 ratio = EE_DIV(p->reserve, p->lifeMax);
        f32 w = D_003F78DC->w;
        f32 h = D_003F78DC->h;
        s32 bx = x + FUN_0019c300(player == 0 ? 0x4B : 8);
        s32 by = y + FUN_0019c328(9);

        FUN_001b3470(D_003F78DC, bx, by, 6, 0x80808080, bx, by, bx + EE_INT(ratio * w), by + (s32) h, 0, 0);
    }
    FUN_001b3450(D_003F7920[player], x, y, 6, 0x80808080);
    if (D_003FABF0 == 1 && FUN_001ccca8(player) == 0 && !(actor_get_flags(p->actor) & 0x800000)) {
        Img **s = &D_003F78F0[player];
        s32 ox = FUN_0019c300(-0x10);
        s32 oy = FUN_0019c328(-0xC);

        FUN_001b3450(*s, x + ox, y + oy, 6, 0x80808080);
    }
    other = player_pad_index(player);
    if (game_is_paused() == 0 && FUN_001ccca8(other) == 0) {
        char *base;
        __SIZE_TYPE__ off = other * (__SIZE_TYPE__)sizeof(Player);
        Player *q;

        /* q = &tbl[other]. Os asm vazios nao geram codigo: sem eles sai madd; o primeiro acerta a ordem do mult e o
           segundo da prioridade a base na alocacao (v0). */
#ifdef __mips__
        __asm__("" : "=r" (base), "=r" (off) : "0" (tbl), "1" (off));
        __asm__("" : "=r" (base) : "0" (base), "r" (base), "r" (base));
#else
        base = (char *)tbl;
#endif
        off += (__SIZE_TYPE__)base;
        q = (Player *)off;

        if (q->actor != 0 && !(actor_get_flags(q->actor) & 0x800000)) {
            if (D_003F7978[other] == 0) {
                if (pad_input(player)->buttons & 4) {
                    D_003F7978[other] = 1;
                    FUN_001682c8(other);
                }
            } else {
                if (!(pad_input(player)->buttons & 4)) {
                    D_003F7978[other] = 0;
                    FUN_001682e8(other);
                }
            }
            if (D_003F7968[other] != 0)
                FUN_00168310(other, x);
        }
    }
    FUN_00168248(other);
}
