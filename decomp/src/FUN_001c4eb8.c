typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct Ram_D_006C2D60
{
    u8 f0;
    char pad1[0x3];

    u8 f4;
    char pad5[0x1];

    u8 f6;
    char pad7[0x5];

    f32 fC;
    f32 f10;
    f32 f14;

    char pad18[0x2C];

    f32 f44;
    f32 f48;

    char pad4C[0x20];

    /* Completa o tamanho da entrada para 0xB8. */
    u8 pad6C[0x4C];
};

struct FUN_001c4eb8_Context
{
    u8 pad00[0x368];
    s32 hero_index;

    u8 pad36C[0x60];
    s32 flag;
};

extern struct Ram_D_006C2D60 D_006C2D60[];

void FUN_001c4eb8(struct FUN_001c4eb8_Context *arg0)
{
    struct Ram_D_006C2D60 *entry;
    s32 updated;

    if (arg0->flag == 0)
    {
        entry = D_006C2D60 + arg0->hero_index;

        updated = entry->f6 - 2;

        entry->f6 = updated;

        if ((s8)updated < 0)
        {
            entry->f6 = 0;
        }
    }
}
