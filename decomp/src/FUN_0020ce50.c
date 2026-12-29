/* FUN_0020ce50 (SpellLeapingFuryKick): desenha o modelo do rastro nos dois pés do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Hit { f32 time; u32 bone : 5; u32 b : 5; u32 c : 1; } Hit;

typedef struct SpellLeapingFuryKick {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    s32 end;                /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Hit hit[6];             /* 0x3C */
    s32 count;              /* 0x6C */
    s32 cur;                /* 0x70 */
    void *x74;              /* 0x74 */
    void *x78;              /* 0x78 */
} SpellLeapingFuryKick;

typedef struct Mat34 { f32 m[9]; V3 pos; } Mat34;

extern Mat34 FUN_00189318(Owner *, s32);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);

static inline void m_copy(Mat34 *d, Mat34 *s) { *d = *s; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

void SpellLeapingFuryKick_v5(SpellLeapingFuryKick *self)
{
    Mat34 m = FUN_00189318(self->o, 0);
    V3 p;
    Mat34 t;
    Mat34 *mp;

    FUN_00141bf0(&m, 2, 0x4000);
    v3_set(&p, m.pos.x, m.pos.y, m.pos.z);
    gs_send_registers(self->x74, self->x78, 1, BYREF_ARG(p), &m, 0, -1, 0, 0);
    t = FUN_00189318(self->o, 1);
    mp = &m;
    *mp = t;
    FUN_00141bf0(mp, 2, 0x4000);
    v3_set(&p, m.pos.x, m.pos.y, m.pos.z);
    gs_send_registers(self->x74, self->x78, 1, BYREF_ARG(p), mp, 0, -1, 0, 0);
}
