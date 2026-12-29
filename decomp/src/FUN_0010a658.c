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
    u8 unk150;
};
extern s16 FUN_0010a5e8(struct Obj *a0);
extern s16 FUN_0010a5f0(struct Obj *a0);
extern f32 FUN_0010a5f8(struct Obj *a0);

s32 FUN_0010a658(struct Obj *self, char *p)
{
    char *buf = p;
    s32 i, j;

    *(f32 *)p = D_006BC8F0.x; p += 4;
    *(f32 *)p = D_006BC8F0.y; p += 4;
    *(f32 *)p = D_006BC8F0.z; p += 4;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            *(f32 *)p = D_006BC800[j][i]; p += 4;
        }
    }
    *(s16 *)p = FUN_0010a5e8(self); p += 2;
    *(s16 *)p = FUN_0010a5f0(self); p += 2;
    *(s32 *)p = self->unk50; p += 4;
    *(s32 *)p = self->unk54; p += 4;
    *(f32 *)p = self->unk80; p += 4;
    *(f32 *)p = self->unkC4; p += 4;
    *(f32 *)p = FUN_0010a5f8(self); p += 4;
    *(u8 *)p = self->unk150; p += 1;
    return p - buf;
}
