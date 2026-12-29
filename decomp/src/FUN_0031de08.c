#include "../include/function_names.h"
typedef struct { int name[4]; signed char empty; char pad[35]; } SaveSlot;   /* 0x34 bytes */
extern SaveSlot D_006D05A0[];
extern int D_003F9EE8[];                      /* "empty" */
extern void *lib_memset(void *, int, unsigned int);

/* Zera as 6 vagas e marca cada uma como "empty". */
void card_slots_clear(void)
{
    int i;

    lib_memset(D_006D05A0, 0, 6 * 0x34);
    for (i = 0; i < 6; i++) {
        SaveSlot *s = &D_006D05A0[i];
        s->empty = 1;
        __builtin_memcpy(s->name, D_003F9EE8, 6);
    }
}
