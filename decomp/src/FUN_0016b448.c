typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct FUN_0016b448_Object
{
    s16 unk0;           /* +0x00 */
    s16 unk2;           /* +0x02 */

    u8 pad04[0x40];

    f32 unk44;          /* +0x44 */
    f32 unk48;          /* +0x48 */
    s32 unk4C;          /* +0x4C */

    u8 pad50[0x14];

    s32 unk64;          /* +0x64 */
    s32 unk68;          /* +0x68 */
    s32 unk6C;          /* +0x6C */

    u8 pad70[0x08];

    s32 unk78;          /* +0x78 */
};

extern s32 D_003F7918;
extern s32 D_003F7914;

asm(".extern D_003F7918, 4");
asm(".extern D_003F7914, 4");

void FUN_0016b448(struct FUN_0016b448_Object *arg0)
{
    arg0->unk6C = 0;
    arg0->unk44 = -1.0f;
    arg0->unk4C = -1;
    arg0->unk48 = -1.0f;
    arg0->unk78 = 0;

    D_003F7918 = 0;
    D_003F7914 = 0;

    arg0->unk0 = 0;
    arg0->unk68 = 0;
    arg0->unk64 = 0;
    arg0->unk2 = 0;
}
