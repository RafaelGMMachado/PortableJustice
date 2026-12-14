struct O { int x0; void *x4; };
extern int FUN_00325d18(void *, int, int **);

int FUN_0019e000(struct O *o, int addr, int **phys)
{
    return FUN_00325d18(o->x4, addr, phys) == 0;
}
