#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Tgt {
    char pad0[8];
    struct Dst *f8;
} Tgt;

typedef struct Dst {
    char pad0[0x12A0];
    s32 f12A0;
} Dst;

typedef struct Ent {
    Tgt *p0;
    char pad4[0x1C];
    s32 f20;
    s32 f24;
    char pad28[0xC];
    s16 f34;
    char pad36[0x3C - 0x36];
} Ent;

typedef struct Self {
    s32 count;
    char pad4[0x20];
    Ent *ents;
    char pad28[0x6C - 0x28];
    void *p6C;
    char pad70[0x7C - 0x70];
    void *p7C;
} Self;

extern s8 D_006A6800[];
extern char *D_006B0440[];
extern void FUN_001b3560(void *);
extern void FUN_00177758(void);
extern void heap_free(void *);
extern void FUN_001b3520(void);

void FUN_001b4de0(Self *self) {
    s32 i;
    Ent *e;

    for (i = 0; i < self->count; i++) {
        s32 k;
        e = &self->ents[i];
        if (e->f34 != 0) {
            k = D_006A6800[e->f34];
            if (k != -1) {
                FUN_001b3560(D_006B0440[k] + e->f20);
            }
        }
        if (e->f24 & 0x80) {
            Tgt *q = e->p0;
            if (q->f8 != 0) {
                q->f8->f12A0 = 0;
                q->f8 = 0;
            }
        }
    }
    FUN_00177758();
    if (self->p6C != 0) FUN_001b3560(self->p6C);
    if (self->p7C != 0) {
        heap_free(self->p7C);
        self->p7C = 0;
    }
    FUN_001b3520();
}
