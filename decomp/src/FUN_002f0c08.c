/* FUN_002f0c08: maquina de estados de um chefe, guiada pelo contador de quadros f490.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })

typedef struct Held {
    char *vt;               /* 0x000 */
    char p4[0x160];
    f32 f164;
    s32 f168;
    char p16c[4];
    s32 f170;
} Held;

typedef struct Fx {
    char p0[0x134];
    s32 flags;
    char p138[0x4C];
    s32 f184;
} Fx;

typedef struct Self {
    char *vt;               /* 0x000 */
    char p4[0x48C];
    s32 f490;
    char p494[4];
    V3 goal;                /* 0x498 */
    char p4A4[0x30];
    s32 f4D4;
    char p4D8[4];
    s32 f4DC;
    char p4E0[0x10];
    Held *f4F0;
    char p4F4[4];
    s32 f4F8;
    char p4FC[0x5C];
    s32 f558;
    s32 f55C;
    char p560[0x14];
    s32 f574;
    s32 f578;
} Self;

typedef struct Player {
    char p0[0x6C];
    void *obj;
    char p70[0x48];
} Player;

typedef struct Str { char *p; } Str;

extern Player D_006C2D60[];
extern char D_003E8790[], D_003E87F0[], D_003E8820[], D_003E8980[], D_003E8990[], D_003E89A8[];
extern char D_003F9C18[], D_003F9C20[];
__asm__(".extern D_003F9C18, 16");
__asm__(".extern D_003F9C20, 16");
extern Str D_003F9BB4, D_003F9BB8, D_003F9BBC;
__asm__(".extern D_003F9BB4, 4");
__asm__(".extern D_003F9BB8, 4");
__asm__(".extern D_003F9BBC, 4");

extern f32 FUN_002ca258(void *);
extern void FUN_002caaf0(void *, s32);
extern void FUN_002cb640(void *, V3 *, f32);
extern void FUN_002cb4d0(void *);
extern void FUN_002cae10(void *, const char *);
extern f32 FUN_002ca018(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, s32);
extern void FUN_002a40e0(void *, const char *, s32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(u32);
extern Fx *LooseIceChunk_construct(void *, V3 *, s32);
extern void FUN_0029e7b0(Fx *, s32);
extern void FUN_0029d108(Fx *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_002f11d8(void *);
extern void FUN_002f1d30(void *);
extern void *FUN_00296300(void);
extern void message_queue_add(void *, s32, const char *, const char *, s32, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline s32 gt(s32 a, s32 b) { return a > b; }

void FUN_002f0c08(Self *self)
{
    if (!self->f4D4) {
        f32 dist = FUN_002ca258(self);

        if ((VC(s32, VC(void *, VC(void *, self, 0x120), 0x48), 0x50) & 0x100) || dist < 24.0f) {
            FUN_002caaf0(self, 3);
            self->f4D4 = 1;
            self->f490 = 1;
        } else {
            FUN_002cb640(self, &self->goal, 100.0f);
        }
    }
    if (self->f4D4) {
        if (self->f490 == 1)
            FUN_002cb4d0(self);
        if (self->f490 == 2)
            FUN_002cae10(self, D_003E8980);
        if (self->f490 == 0x2D && self->f4F0) {
            s32 j;

            for (j = 0; j < 2; j++) {
                if (FUN_002ca018(self, j) < 84.0f) {
                    char *base = (char *)D_006C2D60;
                    void **p;

                    base += 0x6C;
                    p = (void **)(base + j * sizeof(Player));

                    if (!(actor_get_flags(*p) & 0x800000))
                        FUN_00163408(10.0f, 10.0f, *p, self, 0x40000020, 0, 0, 0, 0);
                }
            }
        }
        if (self->f490 == 0x3C) {
            s32 i;

            if (self->f4F0) {
                FUN_002a40e0(self->f4F0, D_003E8820, 0x1004);
                {
                    char *o = (char *)self->f4F0;
                    VE *e = VENT(o, 0x10);
                    char *to = o + e->d;

                    ((void (*)(void *, void *))e->f)(to, VC(V3 *, self, 8));
                }
                self->f4F0->f168 = 1;
                self->f4F0->f164 = 1.0f;
                self->f4F0->f170 = 0;
                FUN_00188fd0(self->f4F0, actor_get_flags(self->f4F0) & ~0x200);
            }
            for (i = 14; i >= 0; i--) {
                u16 ang = FUN_00188c60(self) % 0xFFFE;
                V3 dir, pos, ofs;
                Fx *fx;
                s32 n;

                v3_set(&dir, FUN_00142c98(ang), FUN_00142d50(ang), 0.5f);
                {
                    V3 *from = VC(V3 *, self, 8);

                    v3_mul(&ofs, &dir, 48.0f);
                    v3_add(&pos, from, &ofs);
                }
                n = (FUN_00188c60(self) & 3) + 1;
                fx = LooseIceChunk_construct(FUN_0017b380(0x248), &pos, n);
                FUN_0029e7b0(fx, 0x20050);
                FUN_0029d108(fx, 0x5A);
                fx->f184 = 1;
                fx->flags |= 0x400;
            }
        }
        if (self->f490 == 0x5A)
            FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BBC.p, 1), self, 1.0f);
        if (self->f490 == 0x4B && !self->f4DC)
            FUN_002f11d8(self);
        if (gt(self->f490, 0x4B)) {
            f32 d = FUN_002ca018(self, 3);

            if (d < 120.0f && !self->f558) {
                if (--self->f55C < 0) {
                    self->f55C = 0;
                    self->f558 = 1;
                    FUN_002cae10(self, D_003E8990);
                }
            }
            if (self->f558) {
                s32 k = 0x25;

                if (++self->f55C >= k) {
                    if (self->f55C == k) {
                        FUN_002cae10(self, D_003E89A8);
                        if (self->f578 == -1) {
                            self->f578 = FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BB4.p, 1), self, 1.0f);
                            FUN_001a36b8(self->f578);
                        }
                    }
                    FUN_002f1d30(self);
                    if (gt(self->f55C, 0xB4) || d > 180.0f) {
                        self->f558 = 0;
                        FUN_002cae10(self, D_003E87F0);
                        self->f55C = (s32)FUN_00188c60(self) % 60 + 60;
                        if (self->f578 != -1)
                            FUN_001a4038(self->f578);
                        FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BB8.p, 1), self, 1.0f);
                    }
                }
            }
        }
        if (gt(self->f490, 0x258) && !self->f574 && !self->f4F8) {
            self->f574 = 1;
            message_queue_add(FUN_00296300(), 0, D_003F9C18, D_003F9C20, 4, -1);
        }
    }
}
