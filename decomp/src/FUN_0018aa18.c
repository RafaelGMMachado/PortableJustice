#include "../include/function_names.h"
#include "../include/common.h"

/* Inicia as partículas: tabela de deslocamentos, vagas livres e os códigos VIF de cada página. */
typedef struct Ofs { s32 x, y; } Ofs;
typedef struct Quad { char p0[0xE]; s16 life; } Quad;
typedef struct Cur { u32 *p; s32 pad[3]; } Cur;

extern f32 FUN_00142d50(s32);
extern f32 FUN_00142c98(s32);
extern void FUN_00191e88(void *);
extern void FUN_0018afc0(void), FUN_0018e3e8(void), FUN_0018ac50(void);
extern void debug_print(s32, const char *, ...);
extern void task_add(void (*)(void), s32, char *, s32);
extern void task_updateParticles(void);
extern void task_drawParticles(void);

asm(".extern D_003F7E94, 4");
extern s32 D_003F7E94, D_003FAFAC;
extern s16 D_003FAFA8;
extern Ofs D_006168F8[];
extern s32 D_00656C00[];
extern char D_005F4500[];
extern Quad D_00616C00[][256];
extern char D_003D1E38[], D_003D1E68[], D_003D1E78[];

static inline u32 unpack(u32 a, u32 num) {
    a |= num << 16;
    a |= 1 << 24;
    a |= 3 << 26;
    a |= 0x60000000;
    return a;
}
static inline u32 itop(u32 a) { return a | 0x04000000; }
static inline void put(Cur *k, u32 v) { *k->p++ = v; }

void particles_init(void) {
    
    s32 i, j, n, bank;
    Cur k;

    for (i = 0; i < 64; i++) {
        D_006168F8[i].x = (s32)(FUN_00142d50(i << 10) * 5.0f);
        D_006168F8[i].y = (s32)(FUN_00142c98(i << 10) * 5.0f);
    }
    D_003F7E94 = 0;
    D_003FAFAC = 0;
    D_003FAFA8 = 0;
    for (i = 0; i < 32; i++) {
        D_00656C00[i] = -1;
    }
    FUN_00191e88(D_005F4500);
    for (n = 0; n < 64; n++) {
        struct Pg { Quad q[256]; } *pg = (struct Pg *)D_00616C00[n];
        bank = 0;
        for (j = 0; j < 256; j++) {
            if ((j & 31) == 0) {
                s32 b = bank & 1; bank ^= 1;
                k.p = (u32 *)&pg->q[j];
                put(&k, 0); put(&k, 0); put(&k, itop(b ? 128 : 576)); put(&k, unpack(b ? 128 : 576, 60));
                
            } else if ((j & 31) == 31) {
                k.p = (u32 *)&pg->q[j];
                put(&k, 0x14000018); put(&k, 0); put(&k, 0); put(&k, 0);
            } else {
                pg->q[j].life = 0;
            }
        }
    }
    FUN_0018afc0();
    FUN_0018e3e8();
    FUN_0018ac50();
    debug_print(2, D_003D1E38, 0x40000, 0x800);
    task_add(task_updateParticles, 15, D_003D1E68, 2);
    task_add(task_drawParticles, 65, D_003D1E78, 1);
}
