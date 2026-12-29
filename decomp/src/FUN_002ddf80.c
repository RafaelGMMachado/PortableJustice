/* Hipotese: passo de IA; conforme tempo e distancia sorteia um golpe.
 * Devolve 1 quando iniciou alguma acao. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Self {
    char pad0[0x4EC];
    s32 f4EC;              /* 0x4EC */
    char pad4F0[0x18];
    s32 f508;              /* 0x508 */
} Self;

typedef struct Target {
    char pad0[0x3DC];
    s32 f3DC;              /* 0x3DC */
} Target;

extern struct { u32 seed; } D_003F7278;
extern f32 D_003FBC34;
extern f32 D_003FBC38;

extern s32 FUN_002cb948(Self *);
extern s32 FUN_002ca338(Self *);
extern f32 FUN_002ca258(Self *);
extern s32 FUN_002cb710(f32);
extern u32 FUN_00188c60(Self *);
extern Target *FUN_002ca6c8(Self *);
extern void FUN_002da810(Self *);
extern void FUN_002dad58(Self *);
extern void FUN_002dadd8(Self *);
extern void FUN_002dae58(Self *);
extern void FUN_002daf08(Self *);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

s32 FUN_002ddf80(Self *self)
{
    if (FUN_002cb948(self) == 0)
        return 0;
    if ((f32)FUN_002ca338(self) > 15.0f)
        return 0;
    if (FUN_002ca258(self) <= D_003FBC38 && FUN_002cb710(1.0f)) {
        s32 chance = 20;

        if (FUN_002ca258(self) > 180.0f)
            chance = 50;
        if ((s32)(rnd() % 100) < chance && self->f508 == 0)
            FUN_002daf08(self);
    }
    if (FUN_002cb710(1.0f) && self->f4EC != 0 && FUN_002ca258(self) < 240.0f) {
        if ((s32)(rnd() % 100) < 50) {
            FUN_002dae58(self);
            return 1;
        }
    }
    if (FUN_002ca258(self) <= D_003FBC34) {
        s32 r = (u16)(FUN_00188c60(self) % 100);

        if (r < 25) {
            if (FUN_002ca6c8(self)->f3DC != 0)
                return 0;
            FUN_002da810(self);
        } else if (r < 50) {
            FUN_002dad58(self);
        } else if (r < 75) {
            if (FUN_002ca6c8(self)->f3DC != 0)
                return 0;
            FUN_002dadd8(self);
        } else {
            FUN_002dae58(self);
        }
        return 1;
    }
    return 0;
}
