#include "../include/common.h"

/* Opções padrão: som, câmera e vibração (arg -1) e os botões de cada jogador. */
typedef struct Keys { s32 k[9]; } Keys;
typedef struct Opts {
    volatile s32 f0;
    volatile f32 f4;
    f32 f8;
    volatile f32 fC;
    volatile s32 f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34;
    Keys keys[2];   /* 0x38 */
} Opts;

extern void FUN_001a1278(void);

asm(".extern D_003F772C, 4");
extern Opts D_005CD868;
extern volatile f32 D_003F7F80, D_003F7F7C, D_003F72C8;
extern s32 D_003F772C;
extern volatile s32 D_003FAC00, D_003FA9A8, D_003FA9A4, D_003F7F84, D_003F7DF8, D_003F7360, D_003FAC04;
extern s8 D_003F789D;

/* A ordem da soma (base, deslocamento, produto) decide os registradores do original. */
static inline s32 *tecla(s32 p, s32 a) {
    Opts *o = &D_005CD868;
    return (s32 *)((u8 *)o + (56 + a * 4) + p * 36);
}
static inline void padrao(s32 i) {
    *tecla(i, 0) = 64;
    *tecla(i, 1) = 32;
    *tecla(i, 2) = 16;
    *tecla(i, 3) = 128;
    *tecla(i, 7) = 1024;
    *tecla(i, 4) = 8;
    *tecla(i, 5) = 2;
    *tecla(i, 6) = 1;
    *tecla(i, 8) = 4;
}

void FUN_00161b60(s32 who) {
    s32 i;

    if (who == -1) {
        D_003F7F80 = 0.5f;
        D_005CD868.fC = 0.5f;
        D_005CD868.f8 = 0.5f;
        D_003F7F7C = 0.5f;
        FUN_001a1278();
        D_005CD868.f24 = D_003F772C;
        D_003F72C8 = 0.7f;
        D_005CD868.f30 = 1;
        D_003FAC00 = 1;
        D_005CD868.f0 = 0;
        D_003FA9A8 = 1;
        D_005CD868.f20 = 1;
        D_003FA9A4 = D_003F772C;
        D_005CD868.f14 = 1;
        D_003F7F84 = 1;
        D_005CD868.f18 = 1;
        D_003F7DF8 = 1;
        D_005CD868.f28 = 0;
        D_003F7360 = 0;
        D_005CD868.f4 = 0.7f;
        D_005CD868.f34 = 0;
        D_003FAC04 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (who == -1 || i == who) {
            /* Dois ramos iguais, como no original: o compilador os funde. */
            if (D_003F789D == 1) {
                padrao(i);
            } else if (D_003F789D == 0) {
                padrao(i);
            }
        }
    }
}
