#include "../include/function_names.h"
typedef struct {
    unsigned int pad;
    float valor;
} FUN_002660c8_obj;

int CritterSteering_v3(const FUN_002660c8_obj *p)
{
    return p->valor != -1.0f;
}
