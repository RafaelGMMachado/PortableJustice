/* FUN_002538f0: balanca o objeto em z (seno do contador) pela posicao virtual. Nomes sao hipoteses. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj {
    VEnt *vt;
    u8 p4[0x8C];
    s32 f90;
    u8 p94[4];
    f32 f98;
    u8 p9C[8];
    u16 fA4;
} Obj;

extern f32 FUN_00142c98(s32);

static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

void FUN_002538f0(Obj *self)
{
    V3 p;
    V3 q;

    if (self->f90 == 0) {
        self->fA4++;
        {
            VEnt *e = &self->vt[1];
            p = *(V3 *)e->fn((char *)self + e->delta);
        }
        {
            VEnt *e = &self->vt[2];
            char *o = (char *)self + e->delta;
            v3set(&q, p.x, p.y, self->f98 + FUN_00142c98((s16)self->fA4 * 900) * 5.0f);
            ((void (*)(void *, V3 *))e->fn)(o, &q);
        }
    }
}
