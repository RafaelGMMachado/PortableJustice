#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

asm(".extern D_003FA118, 4");
asm(".extern D_003FA11C, 4");
asm(".extern D_003FA120, 4");
asm(".extern D_003FA124, 4");
asm(".extern D_003FA128, 4");
asm(".extern D_003FA130, 8");
asm(".extern D_003FA138, 8");

typedef struct Rect32ead8 {
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
} Rect32ead8;

typedef struct Header32ead8 {
    u8 sig[3];
    u8 version;
    u8 size[4];
} Header32ead8;

typedef struct Sub331158 {
    char pad0[0x7C];
    s32 unk7C;
    char pad80[4];
    s32 unk84;
    char pad88[4];
    void *unk8C;
} Sub331158;

typedef struct Obj32ead8 {
    char pad0[8];
    Sub331158 *unk8;
    Sub331158 *unkC;
    char pad10[4];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    Rect32ead8 unk1C;
    u8 *base;
    s64 pos;
    s64 size;
    s64 unk40;
    u16 unk48;
    char pad4A[6];
    s64 unk50;
    s64 unk58;
    char pad60[0x464];
    void *unk4C4;
    s32 unk4C8;
} Obj32ead8;

extern s32 D_003FA118;
extern s32 D_003FA11C;
extern s32 D_003FA120;
extern s32 D_003FA124;
extern s32 D_003FA128;
extern s64 D_003FA130;
extern s64 D_003FA138;
extern char D_003ED0E8[];
extern char D_003ED110[];
extern char D_003ED128[];
extern char D_003ED140[];
extern char D_003ED160[];
extern char D_003ED178[];
extern char D_003ED190[];
extern char D_003ED1A8[];

extern void debug_print(s32, const char *, ...);
extern void FUN_0032aa70(Obj32ead8 *, Rect32ead8 *);
extern s64 FUN_003448b8(f32);
extern void FUN_0032aea8(Obj32ead8 *);
extern void *FUN_0017c778(s32);
extern Sub331158 *FUN_00331158(void *, u16);
extern void FUN_0032e748(Obj32ead8 *);
extern void FUN_0017c808(void *);

static inline u8 *take2(Obj32ead8 *o) {
    u8 *p = o->base + (s32) o->pos;

    o->pos += 2;
    return p;
}

s32 FUN_0032ead8(Obj32ead8 *self, const char *name, u8 *data) {
    s32 ok = 1;
    Header32ead8 h;
    Rect32ead8 r;

    D_003FA118 = 0;
    D_003FA11C = 0;
    D_003FA120 = 0;
    D_003FA124 = 0;
    D_003FA128 = 0;
    D_003FA130 = 0;
    D_003FA138 = 0;
    debug_print(0x40000, D_003ED0E8, name);
    self->base = data;
    if (data == 0) {
        debug_print(0x40000, D_003ED110, name);
        return 0;
    }
    self->size = 0;
    h = *(Header32ead8 *) data;
    if (h.sig[0] != 'F' || h.sig[1] != 'W' || h.sig[2] != 'S') {
        ok = 0;
    } else {
        self->unk48 = h.version;
    }
    if (ok) {
        self->size = (u64) h.size[0] | ((u64) h.size[1] << 8) | ((u64) h.size[2] << 16) | ((u64) h.size[3] << 24);
        debug_print(0x40000, D_003ED128, (s32) self->size);
        if ((u64) self->size <= 20) {
            ok = 0;
        }
        if (ok) {
            u8 *p;
            s64 w;
            s64 hgt;

            self->pos = 8;
            FUN_0032aa70(self, &r);
            self->unk1C = r;
            w = FUN_003448b8(r.x1 - r.x0);
            hgt = FUN_003448b8(r.y1 - r.y0);
            debug_print(0x40000, D_003ED140, (s32) w, (s32) hgt);
            FUN_0032aea8(self);
            p = take2(self);
            self->unk14 = p[1];
            debug_print(0x40000, D_003ED160, self->unk14);
            self->unk1A = EE_INT(EE_DIV(1.0f, self->unk14) * 1000.0f);
            debug_print(0x40000, D_003ED178, self->unk1A);
            p = take2(self);
            self->unk16 = p[0] | (p[1] << 8);
            debug_print(0x40000, D_003ED190, self->unk16);
            self->unk8 = FUN_00331158(FUN_0017c778(200), self->unk16);
            self->unk8->unk7C = self->unk1A;
            self->unk8->unk8C = self;
            self->unk8->unk84 = 0;
            self->unk18 = 0;
            self->unkC = self->unk8;
            self->unk40 = self->pos;
            D_003FA130 = 0;
            D_003FA138 = 0;
            FUN_0032e748(self);
        }
    }
    debug_print(0x40000, D_003ED1A8);
    self->pos = 0;
    self->size = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk50 = 0;
    self->unk58 = 0;
    if (self->unk4C4 != 0) {
        FUN_0017c808(self->unk4C4);
        self->unk4C4 = 0;
        self->unk4C8 = 0;
    }
    self->base = 0;
    return ok;
}
