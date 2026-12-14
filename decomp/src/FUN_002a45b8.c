typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Primeiro callback: recebe um endereço e retorna um objeto. */
typedef void *(*FUN_002a45b8_Callback1)(void *);

/* Segundo callback: recebe um endereço e um float. */
typedef void (*FUN_002a45b8_Callback2)(void *, f32);

void FUN_002a45b8(void *arg0, f32 arg1)
{
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;

    s16 offset1;
    s16 offset2;

    FUN_002a45b8_Callback1 callback1;
    FUN_002a45b8_Callback2 callback2;

    /* Obtém a tabela virtual do primeiro objeto. */
    temp_v0 = *(void **)arg0;

    /* Lê o offset e o primeiro callback. */
    offset1 = *(s16 *)((u8 *)temp_v0 + 0x148);

    callback1 = *(FUN_002a45b8_Callback1 *)
        ((u8 *)temp_v0 + 0x14C);

    /* Primeira chamada virtual. */
    temp_v0_2 = callback1((u8 *)arg0 + offset1);

    /* Obtém a tabela virtual do objeto retornado. */
    temp_v1 = *(void **)temp_v0_2;

    /* Lê o offset e o segundo callback. */
    offset2 = *(s16 *)((u8 *)temp_v1 + 0x50);

    callback2 = *(FUN_002a45b8_Callback2 *)
        ((u8 *)temp_v1 + 0x54);

    /* Segunda chamada virtual. */
    callback2((u8 *)temp_v0_2 + offset2, arg1);
}
