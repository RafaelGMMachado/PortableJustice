/* FUN_00126738: quando a espera zera, monta a matriz do emissor e solta o efeito.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Track { char pad[0x14]; } Track;
typedef struct Self {
    char pad0[0x10];
    Track track;        /* 0x10 */
    char pad24[0x1C];
    V3 pos;             /* 0x40 */
    f32 spin;           /* 0x4C */
    f32 angle;          /* 0x50 */
    char pad54[4];
    s32 wait;           /* 0x58 */
    s32 fixed;          /* 0x5C */
} Self;

extern s32 D_003F736C;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00143508(Mtx *, V3 *);
extern void FUN_00142318(Mtx *, f32);
extern void FUN_00141bf0(Mtx *, s32, s16);
extern s32 StandardModel_v2(Track *);
extern s32 StandardModel_v4(Track *);
extern s32 StandardModel_v6(Track *);
extern f32 StandardModel_v16(Track *);
extern void gs_send_registers(s32, s32, s32, V3 *, Mtx *, s32, s32, s32, s32);

static inline void clear(Mtx *x) {
    lib_memset(x, 0, sizeof(Mtx));
}

void EffectDropIceChunk_v1(Self *self) {
    Mtx m;
    V3 a;
    V3 b;

    if (self->wait > 0)
        return;
    clear(&m);
    a = self->pos;
    FUN_00143508(&m, &a);
    FUN_00142318(&m, self->angle);
    if (self->fixed != 0) {
        s32 x, y, z;

        FUN_00141bf0(&m, 2, (s32)self->spin);
        x = StandardModel_v2(&self->track);
        y = StandardModel_v4(&self->track);
        z = StandardModel_v6(&self->track);
        a = self->pos;
        gs_send_registers(x, y, 1, &a, &m, 0, z, 0, 0);
    } else {
        s32 x, y, z;

        FUN_00141bf0(&m, 0, D_003F736C * 500);
        FUN_00141bf0(&m, 1, D_003F736C * 1000);
        FUN_00141bf0(&m, 2, D_003F736C * 1500);
        a = self->pos;
        a.z = StandardModel_v16(&self->track);
        x = StandardModel_v2(&self->track);
        y = StandardModel_v4(&self->track);
        z = StandardModel_v6(&self->track);
        b = self->pos;
        gs_send_registers(x, y, 1, &b, &m, 0, z, 0, 0);
    }
}
