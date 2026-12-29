struct O { char pad[0x54]; unsigned short max; unsigned short u56; unsigned short prev; unsigned short cur; };

void FUN_00335298(struct O *o)
{
    if ((o->prev = o->cur++) >= o->max) {
        o->prev = 0;
        o->cur = 1;
    }
}
