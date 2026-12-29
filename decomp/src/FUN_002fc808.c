#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj *o;
    char p4[4];
    s8 name[0x40];    /* 0x8 */
    s32 f48;
};

extern char D_003F9CA0[];
extern char D_003E93E0[];

extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

void TheKeyStateIdle_v1(struct Self *self)
{
    char *group = D_003F9CA0;
    void *tex = lump_get_entry(group, D_003E93E0, 1);

    FUN_00106a88(0.1f, VC(void *, VC(void *, VC(void *, self->o, 36), 8), 11), tex, 0x803);
    if (self->name[0]) {
        tex = lump_get_entry(group, (char *)self->name, 1);
        if (tex) {
            FUN_00106938(VC(void *, VC(void *, VC(void *, self->o, 36), 8), 11), tex, 0x800, 0.2f, 0.2f);
            self->f48 = FUN_001085f8(tex);
        }
        self->name[0] = 0;
    }
}
