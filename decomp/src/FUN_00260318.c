typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/*
 * Estrutura de um registro da tabela de heróis.
 * Tamanho esperado no PS2: 0xB8.
 */
struct Ram_D_006C2D60
{
    u8 f0;
    u8 pad1[0x3];

    u8 f4;
    u8 pad5[0x1];

    u8 f6;
    u8 pad7[0x5];

    f32 fC;
    f32 f10;
    f32 f14;

    u8 pad18[0x2C];

    f32 f44;
    f32 f48;

    u8 pad4C[0x20];

    char *f6C;

    u8 pad70[0x48];
};

/* Estrutura recebida no segundo argumento. */
struct FUN_00260318_Context
{
    u8 pad00[0x4];
    u32 heroIndex;
};

extern struct Ram_D_006C2D60 D_006C2D60[];

char *FUN_00253db8(char *arg0);

void FUN_00260318(
    s32 unused,
    struct FUN_00260318_Context *arg1
)
{
    u32 temp_a0;
    char *name;

    temp_a0 = arg1->heroIndex;

    if (temp_a0 < 2)
    {
        name = D_006C2D60[temp_a0].f6C;
    }
    else
    {
        name = 0;
    }

    FUN_00253db8(name);
}
