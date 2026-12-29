/* Turns three self-relative offsets into pointers. */
#include "../include/function_names.h"
struct Hdr { int a; int b; int o8; int oC; int o10; };
extern void sprite_relocate_block(int);

void FUN_0014d3c0(struct Hdr *h)
{
    h->o8 += (int)h;
    h->oC += (int)h;
    h->o10 += (int)h;
    sprite_relocate_block(h->o10);
}
