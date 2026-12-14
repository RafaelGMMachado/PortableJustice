/* findfunction (Small/Pawn, amx.c): procura o nome na lista de funções nativas. */
typedef int s32;

#define PACKED __attribute__((packed))

typedef s32 (*AMX_NATIVE)(void *amx, s32 *params);

typedef struct {
    const char *name PACKED;
    AMX_NATIVE func PACKED;
} PACKED AMX_NATIVE_INFO;

extern s32 FUN_00374f74(const char *a, const char *b); /* strcmp */

AMX_NATIVE FUN_00323a60(char *name, AMX_NATIVE_INFO *list, s32 number)
{
    s32 i;

    for (i = 0; list[i].name != 0 && (i < number || number == -1); i++)
        if (FUN_00374f74(name, list[i].name) == 0)
            return list[i].func;
    return 0;
}
