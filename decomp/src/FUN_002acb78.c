#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct Slot { s16 delta; s16 index; void *fn; } Slot;
typedef struct Handle { Slot *vt; } Handle;

typedef struct Obj {
    Slot *vt;
    char pad4[0x114];
    s32 i118;
    char pad11C[0x10];
    s16 h12C;
    char pad12E[0x12];
    s32 i140;
} Obj;

extern char D_006CB1F8[];
extern char D_004D5838[];

extern void *lib_memset(void *p, int c, unsigned int n);
extern void FUN_00259510(Obj *self, Mat *m);
extern void FUN_00140fb0(Mat *m);
extern void FUN_00142168(Mat *m, f32 x, f32 y, f32 z);
extern void FUN_00141bf0(Mat *m, s32 axis, s16 angle);
extern void FUN_00141618(Mat *out, Mat *a, Mat *b);
extern void FUN_0017e1f0(void *model, s32 a, s32 idx, V3 *pos, V3 *normal);
extern void FUN_00142640(V3 *out, Mat *m, V3 *in);
extern void particle_add(void *o, V3 *a, void *b, f32 t);
extern void FUN_00256c10(Obj *self, Mat *m, s32 a, s32 b);
extern void Breakable_v24(Obj *self);

#define SLOT(o, off) ((Slot *)((u8 *)(o)->vt + (off)))
#define VFN(o, off, type) ((type)SLOT(o, off)->fn)
#define VTHIS(o, off) ((void *)((u8 *)(o) + SLOT(o, off)->delta))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, const V3 *v, f32 s) { v3_set(r, v->x * s, v->y * s, v->z * s); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline u32 rgba(u32 r, u32 g, u32 b) { return r | (g << 8) | (b << 16); }

static inline void mat_init(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }

static inline Handle *get_handle(Obj *self)
{
    return VFN(self, 0x138, Handle *(*)(void *))(VTHIS(self, 0x138));
}

static inline Handle *get_model(Handle *h)
{
    return VFN(h, 0x10, Handle *(*)(void *))(VTHIS(h, 0x10));
}

void BreakableBarrel_v24(Obj *self)
{
    if (self->i118) {
        Mat world;
        Mat offset;
        Mat rot;
        Mat m;
        V3 p0;
        V3 p1;
        V3 n0;
        V3 n1;
        V3 dir;
        f32 t;

        mat_init(&world);
        FUN_00259510(self, &world);
        mat_init(&offset);
        FUN_00140fb0(&offset);
        FUN_00142168(&offset, 0.0f, 0.0f, VFN(self, 0x38, f32 (*)(void *))(VTHIS(self, 0x38)) * 0.5f);
        mat_init(&rot);
        FUN_00140fb0(&rot);
        FUN_00141bf0(&rot, 1, self->h12C);
        mat_init(&m);
        FUN_00141618(&m, &rot, &offset);
        FUN_00141618(&m, &m, &world);
        v3_set(&p0, 0.0f, 0.0f, 0.0f);
        v3_set(&p1, 0.0f, 0.0f, 0.0f);
        v3_set(&n0, 0.0f, 0.0f, 0.0f);
        v3_set(&n1, 0.0f, 0.0f, 0.0f);
        FUN_0017e1f0(get_model(get_handle(self)), 0, 0, &p0, &n0);
        FUN_0017e1f0(get_model(get_handle(self)), 0, 1, &p1, &n1);
        p0.z += 10.0f;
        p1.z += 10.0f;
        FUN_00142640(&p0, &m, &p0);
        FUN_00142640(&p1, &m, &p1);
        v3_sub(&dir, &p1, &p0);
        for (t = 0.0f; t < 1.0f; t += 0.1f) {
            V3 q;
            V3 d;

            v3_scale(&d, &dir, t);
            v3_add(&q, &p0, &d);
            particle_add(D_006CB1F8, &q, D_004D5838, 0.0f);
        }
        if (self->i140 >= 150) {
            Handle *model = get_handle(self);
            u32 c = VFN(model, 0x50, u32 (*)(void *))(VTHIS(model, 0x50));
            Handle *h = get_handle(self);

            VFN(h, 0x58, void (*)(void *, u32))(VTHIS(h, 0x58), rgba(0x64, (c >> 8) & 0xFF, (c >> 16) & 0xFF));
        }
        FUN_00256c10(self, &m, 1, 1);
    } else {
        Breakable_v24(self);
    }
}
