/* FUN_0022de40 (BarrierWall): atualizacao por quadro: some quando o dono morre, quando outra jaula do mesmo jogador
   comeca ou quando acaba o tempo ou a vida. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8DD0, 4");
asm(".extern D_003F8DD4, 4");

#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
} Obj;

typedef struct Wall {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[8];
    f32 hx, hy;             /* 0x18 */
    char p20[0x48];
    s32 start;              /* 0x68 */
    s32 time;               /* 0x6C */
    f32 health;             /* 0x70 */
    V3 normal;              /* 0x74 */
    s32 player;             /* 0x80 */
} Wall;

typedef struct Hero {
    char p000[0x784];
    s32 state;              /* 0x784 */
} Hero;

typedef struct Player {
    char p00[0x6C];
    Hero *hero;             /* 0x6C */
    char p70[0x48];
} Player;

extern Player D_006C2D60[];
extern s32 D_003F736C;
extern s32 D_003F75AC;
extern s32 D_003F8DD0;
extern s32 D_003F8DD4;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00182110(void *);
extern void FUN_0022d900(Wall *);

void BarrierWall_v23(Wall *self)
{
    s32 t;

    if (D_003F75AC) {
        if (D_006C2D60[self->player].hero == 0 || (actor_get_flags(D_006C2D60[self->player].hero) & 0x800000)
            || D_006C2D60[self->player].hero->state == 12)
            FUN_00182110(self);
    }
    if (self->player == 0) {
        if (D_003F8DD0 != self->start) {
            FUN_00182110(self);
            return;
        }
    } else if (self->player == 1) {
        if (D_003F8DD4 != self->start) goto kill;
    }
    if (D_003F736C % 200 == 0)
        FUN_00188fd0(self, actor_get_flags(self) & ~((s64)0x8000 << 20));
    t = self->time--;
    if (t <= 0 || self->health <= 0.0f)
kill:
        FUN_00182110(self);
    else
        FUN_0022d900(self);
}
