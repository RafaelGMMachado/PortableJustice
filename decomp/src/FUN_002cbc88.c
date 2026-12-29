typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); };
struct Obj__FUN_002cbc88 { struct VEnt *vt; };

struct Player__FUN_002cbc88 {
    char pad0[0x6C];
    s32 f6c;
    struct Obj__FUN_002cbc88 *f70;
    char pad74[0x44];
};

extern struct Player__FUN_002cbc88 D_006C2D60[2];
s32 FUN_001ccca8(s32);
f32 FUN_002ca018(void *, s32);

static inline struct Player__FUN_002cbc88 *PL(s32 i) { return &D_006C2D60[i]; }
void FUN_002cbc88(void *self, f32 range)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i) && PL(i)->f6c) {
            struct Obj__FUN_002cbc88 *o = PL(i)->f70;
            if (FUN_002ca018(self, i) < range)
                o->vt[9].fn((char *)o + o->vt[9].delta, 0);
        }
    }
}
