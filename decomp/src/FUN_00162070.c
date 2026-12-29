/* FUN_00162070: registra os comandos de script e copia a configuração da fase para as globais */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct P {
    s32 a, b, c, d, e, f, g, h, i;
} P;
typedef struct Cfg {
    s32 pad0;
    f32 f4;
    f32 f8;
    f32 fc;
    s32 pad10;
    s32 u14;
    s32 u18;
    s32 pad1c;
    s32 u20;
    s32 u24;
    s32 u28;
    s32 pad2c;
    s32 u30;
    s32 u34;
    P p[2];
} Cfg;

extern Cfg D_005CD868;
extern s32 D_003FACE0[2], D_003FACE8[2], D_003FACF0[2], D_003FACF8[2], D_003FAD00[2], D_003FAD08[2], D_003FAD10[2], D_003FAD18[2], D_003FAD20[2];
extern s32 D_003F7F84, D_003F7360, D_003FA9A8, D_003FA9A4, D_003FAC04, D_003FAC00, D_003F7DF8, D_003F75B0;
extern f32 D_003F72C8, D_003F7F80;
extern s32 D_003FAC0C;
extern s8 D_003FAC6A;
asm(".extern D_003F7F80, 4");
asm(".extern D_003F7DF8, 4");
asm(".extern D_003FAC0C, 4");
asm(".extern D_003F75B0, 4");
extern const char D_003CE370[], D_003CE380[], D_003CE390[], D_003F7748[];

extern void debug_print(s32, const char *);
extern void task_add(void (*)(void), s32, const char *, s32);
extern void task_camera(void);
extern void task_gameDrawAutoMap(void);
extern void task_gameDrawWorld(void);
extern void FUN_00166348(f32);
extern void FUN_001a1278(void);
extern void FUN_001622d8(void);
extern void FUN_001bd9e0(s32);
extern void FUN_001c2ba0(void);
extern void FUN_00179d28(s32);
extern void FUN_0031c410(s32);

static inline void setp(s32 n, s32 a, s32 b, s32 c, s32 d, s32 h, s32 e, s32 f, s32 g, s32 i)
{
    D_003FACE0[n] = a;
    D_003FACE8[n] = b;
    D_003FACF0[n] = c;
    D_003FACF8[n] = d;
    D_003FAD08[n] = h;
    D_003FAD00[n] = e;
    D_003FAD10[n] = f;
    D_003FAD18[n] = g;
    D_003FAD20[n] = i;
}

void FUN_00162070(void)
{
    s32 i;

    debug_print(2, D_003CE370);
    task_add(task_camera, 0xB, D_003F7748, 0);
    task_add(task_gameDrawAutoMap, 0x1D, D_003CE380, 1);
    task_add(task_gameDrawWorld, 0x1E, D_003CE390, 1);
    for (i = 0; i < 2; i++) {
        setp(i, D_005CD868.p[i].a, D_005CD868.p[i].b, D_005CD868.p[i].c, D_005CD868.p[i].d, D_005CD868.p[i].h, D_005CD868.p[i].e, D_005CD868.p[i].f, D_005CD868.p[i].g, D_005CD868.p[i].i);
    }
    FUN_00166348(D_005CD868.fc);
    D_003F7F80 = D_005CD868.f8;
    FUN_001a1278();
    D_003F7F84 = D_005CD868.u14;
    D_003F7360 = D_005CD868.u28;
    D_003F72C8 = D_005CD868.f4;
    D_003F7DF8 = D_005CD868.u18;
    D_003FA9A8 = D_005CD868.u20;
    D_003FA9A4 = D_005CD868.u24;
    D_003FAC04 = D_005CD868.u34;
    D_003FAC00 = D_005CD868.u30;
    FUN_001622d8();
    FUN_001bd9e0(D_003FAC0C);
    FUN_001c2ba0();
    FUN_00179d28(-1);
    D_003FAC6A = 1;
    D_003F75B0 = 0;
    FUN_0031c410(2);
}
