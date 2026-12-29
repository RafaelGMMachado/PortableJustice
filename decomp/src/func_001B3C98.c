/* Le do bloco de dados um s32 e dois bytes usados como bool. Devolve quantos bytes foram lidos. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    u8 pad00[0x6C];
    s32 flag[2];     /* 0x6C */
    u8 pad74[0xC];
    s32 value;       /* 0x80 */
} Obj;

/* Avanca o cursor e le o valor que ficou para tras. */
#define READ(T, p) ((p) += sizeof(T), ((T *)(p))[-1])

s32 Trigger_v27(Obj *self, char *data)
{
    char *start = data;
    s32 i;

    self->value = READ(s32, data);
    for (i = 0; i < 2; i++)
        self->flag[i] = READ(s8, data) != 0;
    return data - start;
}
