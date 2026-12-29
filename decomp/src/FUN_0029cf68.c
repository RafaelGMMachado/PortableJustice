typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x17C];
    s16 timer;        /* 0x180 */
    u8 delay;         /* 0x182 */
};

extern u32 D_003F7280;

extern f32 FUN_00188c88(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

static inline const s32 *imax(const s32 *a, const s32 *b)
{
    return *a < *b ? b : a;
}

static inline u32 rnd(void)
{
    D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F;
    return D_003F7280 >> 16;
}

void FUN_0029cf68(struct Self *self)
{
    if (VC(f32, VC(Obj *, self, 35), 9) >= 0.0f) {
        f32 t = FUN_00188c88(self);

        self->delay = 60;
        self->timer = (s32)(t * 60.0f) + 60;
    } else {
        s32 lo = 1;
        s32 hi = 3;
        u32 r = rnd();
        s32 x = (s32)VC(f32, self, 5) / 6;

        self->timer = (r % 5 + *imax(&lo, imin(&hi, &x))) * 60;
    }
}
