#include "../include/function_names.h"
extern signed char player_pad_index(int);
extern void *pad_input(int);

void *player_pad_input(int i)
{
    return pad_input(player_pad_index(i));
}
