/* FUN_00203198: SpellStanceOfSteel, estado 0. Quando a animacao chega ao evento, aplica o efeito no dono
   (FUN_001f38e0: duracao e reducao, ate 0.75) e passa ao estado 1. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info; /* +0x308 */
} Def;

typedef struct Obj {
    char p000[0xA8];
    char anims[4]; /* +0xA8 */
} Obj;

typedef struct StanceOfSteel {
    char p00[8];
    s32 character;      /* +0x08 */
    Def *def;           /* +0x0C */
    Obj *obj;           /* +0x10 */
    char p14[0x30 - 0x14];
    s32 state;          /* +0x30 */
    s32 ev;             /* +0x34 */
    void *anim;         /* +0x38 */
} StanceOfSteel;

typedef struct Forced { s32 n; } Forced;

extern char D_003D8ED0[];
extern char *D_003A9DE8[];
extern Forced D_003F7F60;

extern s32 FUN_00108860(char *, void *, s32, s32);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern f32 FUN_0019f790(StanceOfSteel *);
extern s32 FUN_001f38e0(Obj *, f32, f32);

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(StanceOfSteel *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void FUN_00203198(StanceOfSteel *self)
{
    if (self->ev != 0 && FUN_00108860(self->obj->anims, self->anim, self->ev, 1) == 0) {
        f32 time;

        self->ev = 0;
        time = power_value(&self->def->info, D_003D8ED0, D_003A9DE8[(u8)get_character(self)]);
        FUN_001f38e0(self->obj, time, fmin_(FUN_0019f790(self), 0.75f));
        self->state = 1;
    }
}
