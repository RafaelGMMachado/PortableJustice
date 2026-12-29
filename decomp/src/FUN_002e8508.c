typedef int s32;
typedef unsigned int u32;
asm(".extern D_003F9B98, 4");
typedef struct Self {
    char p0[0x4AC];
    s32 f4AC;
    s32 state;      /* 0x4B0 */
    char p4B4[8];
    s32 f4BC;
    char p4C0[0xC];
    s32 f4CC;
} Self;

extern char D_003E8440[];
extern u32 D_003F7278;
extern s32 D_003F9B98;
extern s32 FUN_002cae10(Self *, const char *);
extern void FUN_002e8df8(Self *);
extern void FUN_002e8fd0(Self *);

static __inline__ u32 rnd(u32 n)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

void FUN_002e8508(Self *self)
{
    if (self->state == 6) {
        if (++D_003F9B98 == 2) {
            D_003F9B98 = 1;
            if ((s32)rnd(100) < 50) {
                FUN_002e8df8(self);
            } else {
                FUN_002e8fd0(self);
            }
            return;
        }
    }
    self->f4BC = 0;
    self->state = self->f4AC;
    self->f4AC = 6;
    FUN_002cae10(self, D_003E8440);
    self->f4CC++;
}
