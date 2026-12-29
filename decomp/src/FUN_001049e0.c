#include "../include/function_names.h"
struct Cmd { unsigned int n; int a1; int a2; };
extern int FUN_00104810(int, int);
int script_enableWeatherObj(void *state, struct Cmd *c)
{
    if ((c->n >> 2) != 2) {
        return -1;
    }
    if (FUN_00104810(c->a1, c->a2 != 0)) {
        return 0;
    }
    return -1;
}
