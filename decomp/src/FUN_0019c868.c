#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; 
typedef float f32; typedef double f64;
struct Hdr {
    char pad0[0xA];
    s16 step;
    char padC[0x24 - 0xC];
    s32 off;
} __attribute__((packed));
struct Ent { s32 v; } __attribute__((packed));
struct Obj { char p8[8]; struct Hdr *hdr; char pad1[0x30 - 0xC]; s32 f30; char pad[0xD8 - 0x34]; s32 fD8; };
extern s32 FUN_00323b28(void *, void *, s32);
extern s32 FUN_0019c6d8(void);
extern void amx_NumNatives(void *, s32 *);
extern void amx_GetNative(void *, s32, void *);
extern void debug_print(s32, char *, void *);
extern char D_003D27C0[];

void FUN_0019c868(struct Obj *self, void *arg1)
{
    char buf[0x80];
    s32 count;
    s32 i;
    struct Hdr *h;
    struct Ent *p;
    void *sub;
    if (self->f30 & 0x8000) {
        if (self->fD8 != 0) {
            sub = (char *)self + 8;
            if (FUN_00323b28(sub, arg1, -1) == 0)
                self->fD8 = 0;
            if (FUN_0019c6d8() && self->fD8 != 0) {
                amx_NumNatives(sub, &count);
                h = self->hdr;
                p = (struct Ent *)((char *)h + h->off);
                for (i = 0; i < count; i++) {
                    if (p->v == 0) {
                        amx_GetNative(sub, i, buf);
                        debug_print(4, D_003D27C0, buf);
                    }
                    p = (struct Ent *)((char *)p + h->step);
                }
            }
        }
    }
}
