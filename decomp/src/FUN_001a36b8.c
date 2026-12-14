typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 m[4]; } M2;
typedef struct {
    char pad0[0x10];
    M2 m;
    char pad20[4];
    u16 flags;
    char pad26[0x3C - 0x26];
    u8 x3C;
    char pad3D[0x50 - 0x3D];
} Ent;
typedef struct { char pad0[4]; u16 flags; char pad6[0x14 - 6]; } Slot;

extern Ent D_00696A10[];
extern Slot D_006979D8[];


static inline void slotset(Slot *s) { s->flags |= 1; }

void FUN_001a36b8(s32 id)
{
    if (id != -1) {
        if (id & 0x8000) {
            Ent *e = &D_00696A10[id & 0xFF];
            e->x3C = 1;
            e->flags = (e->flags | 4) & ~1;
            D_00696A10[id & 0xFF].m.m[0] = 1.0f;
            D_00696A10[id & 0xFF].m.m[2] = 1.0f;
            D_00696A10[id & 0xFF].m.m[1] = 0.0f;
            D_00696A10[id & 0xFF].m.m[3] = 0.0f;
            return;
        }
        if (id >= 0) {
            slotset(&D_006979D8[id]);
        }
    }
}
