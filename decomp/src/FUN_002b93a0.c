/* FUN_002b93a0: gira aos poucos a matriz do efeito e prende o efeito à posição de um osso do ator.
 * Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { f32 m[3][3]; V3 pos; } Mat;
typedef struct Handle { s32 v[1]; } Handle;
typedef struct Self {
    char *vt;
    Handle h;           /* 0x04 */
    s32 on;             /* 0x08 */
    char _0C[0x34];
    s32 ticks;          /* 0x40 */
    s32 spin;           /* 0x44 */
    s32 angle;          /* 0x48 */
    Mat base;           /* 0x4C */
    V3 off;             /* 0x7C */
} Self;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVP)(void *, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vp(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vi(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vf(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
static inline void vset(void *o, s32 off, void *a) { VE *e = VENT(o, off); ((PFVP)e->f)((char *)o + e->d, a); }

extern void *handle_target(Handle *);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mat *);
extern void FUN_00141bf0(Mat *, s32, s32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }

void StandardMaster_v6(Self *self, void **actor)
{
    if (!self->on)
        return;
    if (self->spin) {
        s32 limit = 15;
        if (vi(handle_target(&self->h), 0x48) > 0)
            limit = 30;
        self->ticks++;
        if (self->ticks >= limit || self->angle > 0) {
            Mat m, r;

            self->ticks = 0;
            if (self->angle < 0x3FFF)
                self->angle += 0x708;
            mat_zero(&m);
            FUN_00140fb0(&m);
            v3_set(&m.pos, self->off.x, self->off.y, self->off.z);
            FUN_00141bf0(&m, 0, (s16)self->angle);
            mat_zero(&r);
            FUN_00141618(&r, &self->base, &m);
            vset(self, 0x50, &r);
        }
    }
    {
        V3 out, pos;
        void *o = *actor;
        void *mdl, *pose;
        s32 yaw, bone;

        v3_set(&out, 0.0f, 0.0f, 0.0f);
        mdl = vp(vp(o, 0x138), 0x10);
        pos = *(V3 *)vp(o, 8);
        yaw = vi(o, 0x18);
        pose = vp(vp(vp(o, 0x120), 0x40), 0x58);
        bone = vi(vp(o, 0x128), 0x48);
        FUN_0017e2c0(mdl, BYREF_ARG(pos), yaw, pose, bone, &out, 0, vf(o, 0x78));
        vset(handle_target(&self->h), 0x10, &out);
    }
}
