#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

/* Interface do objeto virtual. */
struct FUN_0019cc70_Interface
{
    u8 pad00[0x38];
    s16 offset;
    u8 pad3A[0x02];

    s32 (*callback)(void *);
};

/* Contexto principal. */
struct FUN_0019cc70_Context
{
    struct FUN_0019cc70_Interface *interface;

    u8 pad04[0xD8];

    u8 optionDC;
    u8 padDD[0x03];

    u8 dataE0[0x20];

    s32 busy100;
};

/* Entrada da tabela de mensagens de erro. */
struct FUN_0019cc70_ErrorEntry
{
    u32 unk0;
    s32 unk4;
};

/* Função de validação / processamento. */
extern s32 FUN_00325ce8(
    void *arg0,
    s32 *result,
    s32 arg2,
    u32 arg3,
    void *arg4
);

/* Exibição de mensagens de erro. */
extern void debug_print(s32 type, char *message, ...);

/* Finalização do processamento. */
extern void FUN_0019cd88(void *arg0);

/* Globais e tabelas. */
extern char D_003D2930[];
extern char D_003D2980[];
extern char D_003D29B8[];

extern struct FUN_0019cc70_ErrorEntry D_003A5A20[];

s32 ScriptFile_v5(
    struct FUN_0019cc70_Context *arg0,
    s32 arg1
)
{
    s32 result;
    s32 errorCode;
    struct FUN_0019cc70_Interface *interface;

    /*
     * Verifica se o contexto já está ocupado.
     */
    if (arg0->busy100 != 0)
    {
        debug_print(4, D_003D2930);
        return 0;
    }

    result = 0;

    /*
     * Valor especial: não executa o processamento.
     */
    if (arg1 != 0x7FFFFFFF)
    {
        interface = arg0->interface;

        /*
         * Verifica se o objeto permite continuar.
         */
        if (interface->callback(
                (u8 *)arg0 + interface->offset
            ) != 0)
        {
            /*
             * Marca o contexto como ocupado.
             */
            arg0->busy100 = 1;

            /*
             * Executa o processamento.
             *
             * result é um parâmetro de saída.
             * errorCode é o retorno da função chamada.
             */
            errorCode = FUN_00325ce8(
                (u8 *)arg0 + 0x08,
                &result,
                arg1,
                arg0->optionDC,
                (u8 *)arg0 + 0xE0
            );

            /*
             * Libera o contexto.
             */
            arg0->busy100 = 0;

            /*
             * Trata possíveis erros.
             */
            if (errorCode != 0)
            {
                if (errorCode < 0xD)
                {
                    debug_print(
                        4,
                        D_003D2980,
                        D_003A5A20[errorCode].unk4
                    );
                }
                else
                {
                    debug_print(
                        4,
                        D_003D29B8,
                        errorCode
                    );
                }
            }
        }
    }

    /*
     * Finalização.
     */
    FUN_0019cd88(arg0);

    return result;
}
