typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt { short delta; short index; void *fn; };
typedef void (*SetTimeFn)(void *, f32);

typedef struct Sub508 {
    u8 pad0[0x190];
    s32 f190;
} Sub508;

typedef struct Sub50C {
    u8 pad0[0x64];
    s32 f64;
} Sub50C;

typedef struct Obj {
    struct VEnt *vt;   /* 0x0 */
    u8 pad4[0x484];
    s32 state;         /* 0x488 */
    u8 pad48C[4];
    s32 f490;          /* 0x490 */
    u8 pad494[0x1C];
    s32 f4B0;          /* 0x4B0 */
    f32 f4B4;          /* 0x4B4 */
    u8 pad4B8[0x28];
    u8 f4E0[0x28];     /* 0x4E0 */
    Sub508 *f508;      /* 0x508 */
    Sub50C *f50C;      /* 0x50C */
} Obj;

extern char D_006CBEF0[];
extern void FUN_0018b530(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void FUN_00259790(Obj *, s32, V3 *, void *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

void FUN_002dd048(Obj *self)
{
    V3 pos;

    self->state = 0xB;
    self->f4B0 = 1;
    self->f490 = 0;
    self->f508->f190 = 1;
    ((SetTimeFn)self->vt[8].fn)((char *)self + self->vt[8].delta, self->f4B4 / 3.0f);
    FUN_0018b530(D_006CBEF0, 0xFF, 0x32, 0, 0x14, 0xFF, 0x32, 0, 12.0f, 12.0f, 0.0f, 0x14, 0, 1, 6, 0);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    FUN_00259790(self, 9, &pos, self->f4E0);
    self->f50C->f64 = 0;
}
