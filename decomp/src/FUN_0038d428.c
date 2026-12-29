#include "../include/function_names.h"
extern char D_003B7E18[];
extern void PlayerState_construct_0038d2a8(char *);
extern void handle_set(char *, int);

char *PlayerStateJumpAutoHit_construct_0038d428(char *o)
{
    PlayerState_construct_0038d2a8(o);
    *(int *)(o + 0x10) = 0;
    *(char **)(o + 0xC) = D_003B7E18;
    handle_set(o + 0x10, 0);
    return o;
}
