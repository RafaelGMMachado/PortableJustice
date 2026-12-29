typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt { short delta; short index; void *fn; };
typedef V3 *(*GetFn)(void *);
typedef void (*SetFn)(void *, V3 *);

typedef struct Obj {
    struct VEnt *vt;       /* 0x0 */
    u8 pad4[0x8C];
    s32 f90;               /* 0x90 */
    u8 pad94[4];
    f32 floor;             /* 0x98 */
    f32 vel;               /* 0x9C */
} Obj;

asm(".extern D_003F736C, 4");
extern struct { s32 v; } D_003F736C;
extern void FUN_002539c0(Obj *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

void FUN_00253800(Obj *self)
{
    if (self->f90 != 0) {
        V3 pos;
        V3 next;

        pos = *((GetFn)self->vt[1].fn)((char *)self + self->vt[1].delta);
        if (pos.z < self->floor) {
            self->vel = 0.0f;
            self->f90 = 0;
            pos.z = self->floor;
            FUN_002539c0(self, D_003F736C.v);
        } else {
            self->vel -= 8.333334f;
        }
        {
            struct VEnt *e = &self->vt[2];
            char *t = (char *)self + e->delta;
            v3_set(&next, pos.x, pos.y, pos.z + self->vel * (1.0f / 60.0f));
            ((SetFn)e->fn)(t, &next);
        }
    }
}
