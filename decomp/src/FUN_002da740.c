/* FUN_002da740: encerra o estado se o alvo for um dos herois e a animacao permitir. Nomes sao hipoteses. */
typedef unsigned char u8; typedef int s32;

typedef struct Player { u8 p0[0x6C]; void *obj; u8 p70[0x48]; } Player;
typedef struct Self { u8 p0[0x490]; s32 timer; } Self;

extern char D_003E7870[];
extern char D_003E78A8[];
extern char D_006C7400[];
extern Player D_006C2D60[];

extern s32 FUN_002cb230(Self *, char *);
extern void *FUN_002ca6c8(Self *);
extern void FUN_002da5e8(Self *);

static inline s32 is_hero(void *t) {
    s32 r = 0;

    if (t == D_006C7400 || (D_006C2D60[0].obj != 0 && t == D_006C2D60[0].obj) || (D_006C2D60[1].obj != 0 && t == D_006C2D60[1].obj))
        r = 1;
    return r;
}

static inline s32 after(Self *s, s32 n) { return s->timer > n; }
void FUN_002da740(Self *self)
{
    if (FUN_002cb230(self, D_003E7870) != 0) {
        FUN_002da5e8(self);
    } else {
        s32 hero = is_hero(FUN_002ca6c8(self));

        if (after(self, 10) && hero && FUN_002cb230(self, D_003E78A8) == 0)
            FUN_002da5e8(self);
    }
}
