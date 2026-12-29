struct O { char pad[0x20]; int unk20; };
extern void FUN_00327c80(struct O *o);

struct O *FUN_00327c50(struct O *o)
{
    o->unk20 = 0;
    FUN_00327c80(o);
    return o;
}
