typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Rng { u32 seed; };
extern struct Rng D_003F7278;
struct Bits { u32 mask : 4; u32 count : 3; u32 rest : 25; };
union BU { struct Bits b; u8 byte; };
struct Self { char pad[0x24]; union BU u; };

void FUN_001e4670(struct Self *self)
{
    s32 i = 0;
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    self->u.b.count = (s32)(D_003F7278.seed >> 16) % 3 + 1;
    if (self->u.b.count) {
        do {
            D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
            if ((f32)(s32)(D_003F7278.seed >> 16) * 0.000015258789f > 0.5f)
                self->u.b.mask = self->u.byte | (1 << i);
            i++;
        } while (i < self->u.b.count);
    }
}
