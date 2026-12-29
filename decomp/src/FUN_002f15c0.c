/* FUN_002f15c0: escolhe a proxima acao do inimigo pela distancia ao alvo, pelo tempo no estado e
 * por sorteio. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    char pad0[0x490];
    s32 time;               /* 0x490 */
    char pad494[0x10];
    V3 goal;                /* 0x4A4 */
    char pad4B0[0x20];
    s32 count;              /* 0x4D0 */
    char pad4D4[0xC];
    s32 limit;              /* 0x4E0 */
} Obj;

extern u32 D_003F7278;
extern f32 D_003FBD04;
extern f32 D_003FBD08;
#ifdef __mips__
asm(".extern D_003FBD04, 4");
asm(".extern D_003FBD08, 4");
#endif
extern char D_003E89D8[];
extern char D_003E89E8[];
extern char D_003E89F8[];
extern f32 FUN_002ca018(Obj *, s32);
extern void FUN_002f00a8(Obj *);
extern void FUN_002f1c90(Obj *, s32);
extern void FUN_002f1b40(Obj *, s32);
extern void FUN_002eb990(Obj *);
extern u32 FUN_00188c60(Obj *);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_002cb640(Obj *, V3 *, f32);
extern void FUN_002ec448(Obj *);

static inline s32 rnd(u32 n)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline s32 waited(Obj *o, s32 n)
{
    return o->count > n;
}

void FUN_002f15c0(Obj *self)
{
    f32 dist = FUN_002ca018(self, 3);

    if (self->time >= 150) {
        if (rnd(100) >= 40) {
            if (dist < D_003FBD04) {
                FUN_002f00a8(self);
                return;
            }
            if (D_003FBD04 < dist && dist < D_003FBD08) {
                FUN_002f1c90(self, 0xB4);
                return;
            }
            if (!(D_003FBD08 < dist)) {
                return;
            }
            if (rnd(100) < 50) {
                FUN_002f1b40(self, 0);
                return;
            }
        }
        FUN_002eb990(self);
    } else {
        self->count++;
        if (dist < 36.0f) {
            u16 k = FUN_00188c60(self) % 3;

            if (k == 0 && waited(self, 90)) {
                self->count = 0;
                FUN_002cae10(self, D_003E89E8);
                return;
            }
            if (k == 1 && waited(self, 90)) {
                FUN_002cae10(self, D_003E89F8);
                self->count = 0;
            } else if (k == 2 && waited(self, 90)) {
                if (rnd(100) < 50) {
                    FUN_002cae10(self, D_003E89D8);
                } else {
                    FUN_002f00a8(self);
                }
                self->count = 0;
            }
        } else {
            FUN_002cb640(self, &self->goal, 10.0f);
            if (self->time == self->limit) {
                FUN_002ec448(self);
            }
        }
    }
}
