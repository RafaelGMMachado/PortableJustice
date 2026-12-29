typedef int s32;
typedef unsigned int u32;

typedef struct Self {
    char pad0[0x490];
    s32 state;
    char pad494[0x508 - 0x494];
    s32 pending;
} Self;

extern char D_003E88D8[];
extern u32 D_003F7278;
extern void FUN_002cae10(Self *, char *);
extern void FUN_002f1528(Self *, s32);
extern void FUN_002f19f8(Self *);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline s32 gt(s32 a, s32 b) { return a > b; }

/* Troca a animacao no estado 0xF e, depois de 0x87, escolhe o proximo golpe. */
void FUN_002eb8d0(Self *self)
{
    if (self->state == 0xF && self->pending != 0) {
        FUN_002cae10(self, D_003E88D8);
        self->pending = 0;
    }
    if (gt(self->state, 0x87)) {
        if ((s32)(rnd() % 100) < 0x21) {
            FUN_002f1528(self, 1);
        } else {
            FUN_002f19f8(self);
        }
    }
}
