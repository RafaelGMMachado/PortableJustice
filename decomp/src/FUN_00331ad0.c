struct E { char pad[0x30]; int u30; };

extern struct E *FUN_00328930(void *o, const char *name);
extern struct E *FUN_00331b40(void *o, const char *name, int x);

int FUN_00331ad0(void *o, const char *name, int x)
{
    struct E *e;

    if (name != 0) {
        e = FUN_00328930(o, name);
        if (e == 0) {
            e = FUN_00331b40(o, name, x);
        }
    } else {
        return 0;
    }
    if (e != 0) {
        return e->u30;
    }
    return 0;
}
