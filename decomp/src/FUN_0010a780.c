typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct V3 { f32 x, y, z; } V3;
extern f32 D_006BC800[][3];
extern V3 D_006BC8F0;
struct Obj {
    char pad0[0x50];
    s32 unk50;
    s32 unk54;
    char pad58[0x28];
    f32 unk80;
    char pad84[0x40];
    f32 unkC4;
    char pad[0x8c-0x4];
    s8 unk150;
};
extern void FUN_00109db0(struct Obj *a0, s16 v);
extern void FUN_00109db8(struct Obj *a0, s16 v);
extern void FUN_00109dc0(struct Obj *a0, f32 v);

s32 FUN_0010a780(struct Obj *self, char *p)
{
    char *buf = p;
    s32 i, j;

    D_006BC8F0.x = *(f32 *)((p += 4) - 4);
    D_006BC8F0.y = *(f32 *)((p += 4) - 4);
    D_006BC8F0.z = *(f32 *)((p += 4) - 4);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            D_006BC800[j][i] = *(f32 *)((p += 4) - 4);
        }
    }
    FUN_00109db0(self, *(s16 *)((p += 2) - 2));
    FUN_00109db8(self, *(s16 *)((p += 2) - 2));
    self->unk50 = *(s32 *)((p += 4) - 4);
    self->unk54 = *(s32 *)((p += 4) - 4);
    self->unk80 = *(f32 *)((p += 4) - 4);
    self->unkC4 = *(f32 *)((p += 4) - 4);
    FUN_00109dc0(self, *(f32 *)((p += 4) - 4));
    {s8 t = *(s8 *)((p += 1) - 1); self->unk150 = t;}
    return p - buf;
}
