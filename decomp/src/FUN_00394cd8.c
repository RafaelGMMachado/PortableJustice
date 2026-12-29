#include "../include/function_names.h"
extern char D_006EBEA0[];
extern char D_003E3DA8[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CreatureBehavior_type(void)
{
    if (*(int *)D_006EBEA0 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EBEA0, D_003E3DA8, &D_003FC160);
    }
    return D_006EBEA0;
}
