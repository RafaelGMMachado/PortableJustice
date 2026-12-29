#include "../include/function_names.h"
#include "../include/common.h"

/* Inicializa um corpo rigido em caixa (hipotese): massa, inercia, orientacao. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Quat { f32 x, y, z, w; } Quat;
typedef struct Body {
    f32 invMass;        /* 0x00 */
    V3 invInertia;      /* 0x04 */
    char pad10[0xC];
    Quat q;             /* 0x1C */
    s32 pad2C[3];
    V3 unk38;           /* 0x38 */
    char mtx[0x48];     /* 0x44 */
    char unk8C[0xC];    /* 0x8C */
} Body;

extern struct { u32 seed; } D_003F7278;
extern void *lib_memset(void *p, s32 c, s32 n);
extern void FUN_00142bb0(Quat *q);
extern void FUN_00108af8(void *m, Quat *q);
extern void FUN_00108bc0(Body *b, void *out);

static inline s32 rnd16(void) {
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 rndf(void) {
    return (f32)rnd16() * (1.0f / 65536.0f);
}

void FUN_001094a0(Body *self, f32 mass, f32 density, f32 x, f32 y, f32 z) {
    lib_memset(self, 0, 0x98);
    self->q.z = 1.0f;
    density *= mass;
    self->invMass = 1.0f / mass;
    self->invInertia.x = 12.0f / (density * (y * y + z * z));
    self->invInertia.y = 12.0f / (density * (x * x + z * z));
    self->invInertia.z = 12.0f / (density * (x * x + y * y));
    self->q.w = rndf();
    FUN_00142bb0(&self->q);
    self->unk38.x = 0.0f;
    self->unk38.y = 0.0f;
    self->unk38.z = 0.0f;
    FUN_00142bb0(&self->q);
    FUN_00108af8(self->mtx, &self->q);
    FUN_00108bc0(self, self->unk8C);
}
