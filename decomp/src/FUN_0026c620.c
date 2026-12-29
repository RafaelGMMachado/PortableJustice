#include "../include/function_names.h"
typedef unsigned char u8; typedef signed short s16; typedef unsigned short u16;
typedef signed int s32; typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    struct VEnt *vt;
    char pad4[0x58 - 4];
    u32 f58;
    u32 f5C;
    char pad60[0xCA - 0x60];
    u16 fCA;
    char padCC[2];
    u16 fCE;
    char padD0[0xEC - 0xD0];
    u8 fEC;
    char padED[7];
    u8 fF4;
} Self;

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))
#define PUT(T, v) *(T *)p = (v); p += sizeof(T)

static inline s32 get_i(Self *o) { Obj *a = GET(o, 39); return ((IntFn)a->vt[8].fn)(VTHIS(a, 8)); }

static inline void put_w(u8 **p, u64 v) { *(s32 *)*p = v; *p += 4; }

s32 Breakable_v28(Self *self, u8 *p)
{
    u8 *start = p;

    PUT(u8, self->fEC);
    PUT(u8, self->fF4);
    PUT(u8, 0);
    PUT(u8, 0);
    PUT(u16, self->fCA);
    PUT(u16, self->fCE);
    PUT(s32, get_i(self));
    { u64 v = self->f5C; PUT(s32, v); }
    { u64 v = self->f58; PUT(s32, v); }
    return p - start;
}
