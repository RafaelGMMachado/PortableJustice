#include "../include/function_names.h"
extern char D_003B5F38[];
extern void DArray_GadsManagerImpl_LoadData_destroy(void *, int);
extern void HashTable_CellHashKey_GadsQueryResult_destroy(void *, int);
extern void DArray_DataTable_destroy(void *, int);
extern void GadsManager_destroy(void *, int);
extern void heap_free(void *);

void GadsManagerImpl_destroy(char *self, int flags)
{
    *(char **)self = D_003B5F38;
    DArray_GadsManagerImpl_LoadData_destroy(self + 0x5C, 2);
    HashTable_CellHashKey_GadsQueryResult_destroy(self + 0x18, 2);
    DArray_DataTable_destroy(self + 4, 2);
    GadsManager_destroy(self, 0);
    if (flags & 1)
        heap_free(self);
}
