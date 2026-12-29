typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 delta;
    s16 pad;
    V3 *(*fn)(void *);
} VEnt;

typedef struct {
    VEnt *vt;
    u8 pad4[0x4A4 - sizeof(VEnt *)];
    f32 x;
    f32 y;
    u8 pad4AC[0x4B8 - 0x4AC];
    s32 time;
    u8 pad4BC[0x4FC - 0x4BC];
    void *f4FC;
    void *f500;
    s32 pad504[2];
    void *f50C;
    void *f510;
    void *f514;
    void *f518;
    s32 pad51C[2];
    void *f524;
    void *f528;
    V3 f52C;
    V3 f538;
    u8 pad544[0x5A4 - 0x544];
    V3 f5A4;
    V3 f5B0;
} Obj;

extern f32 sqrtf(f32);
extern s32 FUN_002ca670(Obj *self);
extern void FUN_002cae10(Obj *self, const char *name);
extern void FUN_002caaf0(Obj *self, s32 state);
extern void FUN_002c7858(Obj *self);
extern void FUN_002a4b10(void *fx, V3 *pos, s32 arg);
extern char D_003E6D10[];

static inline s32 gt(s32 a, s32 b) { return a > b; }
static inline V3 *get_pos(Obj *o) { return o->vt[1].fn((char *)o + o->vt[1].delta); }
static inline f32 dist2d(Obj *o)
{
    V3 *p = get_pos(o);
    f32 dx = p->x - o->x;
    f32 dy = p->y - o->y;
    return sqrtf(dx * dx + dy * dy);
}

void FUN_002c76d0(Obj *self)
{
    if (dist2d(self) < 75.0f || FUN_002ca670(self) != 0 || self->y < get_pos(self)->y) {
        FUN_002cae10(self, D_003E6D10);
        FUN_002caaf0(self, 3);
        if (gt(self->time, 0xB4)) {
            FUN_002c7858(self);
        }
    }
    if (self->time == 0x3C) {
        if (self->f4FC != 0) {
            FUN_002a4b10(self->f514, &self->f538, 0);
        }
        if (self->f510 != 0) {
            FUN_002a4b10(self->f528, &self->f5B0, 0);
        }
    }
    if (self->time == 0x5A) {
        if (self->f500 != 0) {
            FUN_002a4b10(self->f518, &self->f52C, 0);
        }
        if (self->f50C != 0) {
            FUN_002a4b10(self->f524, &self->f5A4, 0);
        }
    }
}
