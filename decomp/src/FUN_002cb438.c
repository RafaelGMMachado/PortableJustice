struct VEnt { short delta; short index; void *(*fn)(void *); };
struct B { char pad[0x10]; unsigned char b10; };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)

unsigned char FUN_002cb438(void *self)
{
    void *a = VC(self, 36);
    void *b = VC(a, 7);
    struct B *c = VC(b, 10);
    return c->b10;
}
