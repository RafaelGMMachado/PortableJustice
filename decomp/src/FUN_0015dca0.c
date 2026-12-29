#include "../include/function_names.h"
extern char D_003B5F38[];
extern char D_003CCE68[];

extern void GadsManager_construct(void *);
extern void DArray_DataTable_construct(void *);
extern void HashTable_CellHashKey_GadsQueryResult_construct(void *, int, char *);
extern void DArray_GadsManagerImpl_LoadData_construct(void *);

char *GadsManagerImpl_construct(char *self)
{
    int none;

    GadsManager_construct(self);

    *(char **)self = D_003B5F38;

    DArray_DataTable_construct(self + 4);

    HashTable_CellHashKey_GadsQueryResult_construct(
        self + 0x18,
        0x2CEC,
        D_003CCE68
    );

    *(int *)(self + 0x58) = 0;

    none = -1;
    /* asm vazio (0 instruções): sem ele o store de -1 não cai no delay slot */
    asm("" : "=r"(none) : "0"(none));
    *(int *)(self + 0x54) = none;

    DArray_GadsManagerImpl_LoadData_construct(self + 0x5C);

    *(int *)(self + 0x70) = 0;

    return self;
}
