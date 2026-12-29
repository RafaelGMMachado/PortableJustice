#include "../include/function_names.h"
typedef __PTRDIFF_TYPE__ Arg; /* inteiro ou ponteiro de saída, conforme o comando */

extern int card_service(int cmd, Arg arg, int n);

/* Serviço de comandos do memory card. */
int card_command(int cmd, Arg arg, int n)
{
    return card_service(cmd, arg, n);
}
