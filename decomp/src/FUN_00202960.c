/* FUN_00202960: SpellHeatVision, dano no alvo preso pelo raio. Mantem o alvo queimando e, a cada 15 quadros,
   aplica o dano; solta o alvo quando ele morre (flag 0x800000). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x100];
    char pos[0x308 - 0x100]; /* +0x100 */
    Power info;              /* +0x308 */
} Def;

typedef struct HeatVision {
    char p00[8];
    s32 character;      /* +0x08 */
    Def *def;           /* +0x0C */
    void *obj;          /* +0x10 */
    char p14[0x20 - 0x14];
    s32 f20;            /* +0x20 */
    char p24[0x34 - 0x24];
    void *target;       /* +0x34 */
} HeatVision;

typedef struct Forced { s32 n; } Forced;

extern char D_003D8ED0[];
extern char D_003D8E50[];
extern char *D_003A9DE8[];
extern Forced D_003F7F60;
extern s32 D_003F736C;

extern void *handle_target(void **);
extern void handle_set(void **, void *);
extern s64 actor_get_flags(void *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern s32 effect_on_fire_add(void *, s32, void *);
extern f32 FUN_0019f790(HeatVision *);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(HeatVision *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void spell_heat_vision_burn(HeatVision *self)
{
    void **h = &self->target;
    s32 n;
    f32 dmg;

    if (self->target == 0)
        return;
    if (actor_get_flags(handle_target(h)) & 0x800000)
        return;
    n = 15;
    effect_on_fire_add(handle_target(h),
                 (s32)(fmax_(2.0f, power_value(&self->def->info, D_003D8ED0, D_003A9DE8[(u8)get_character(self)])) * 60.0f),
                 self->obj);
    if (D_003F736C % n == 0) {
        self->f20 = D_003F736C;
        dmg = FUN_0019f790(self) * (1.0f / 60.0f) * (f32)n;
        FUN_001acd30(handle_target(h), self->obj, self->def->pos);
        {
            void *t = handle_target(h);
            void *obj = self->obj;

            FUN_00163408(dmg, dmg + power_value(&self->def->info, D_003D8E50, D_003A9DE8[(u8)get_character(self)]) * dmg, t, obj, 0x30, 0, 0, 0, 0);
        }
        if (actor_get_flags(handle_target(h)) & 0x800000)
            handle_set(h, 0);
    }
}
