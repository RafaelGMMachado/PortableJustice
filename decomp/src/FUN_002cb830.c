struct VEnt { short delta; short index; void *(*fn)(void *); };
struct FEnt { short delta; short index; float (*fn)(void *); };
#define VC(o, n) ((struct VEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct VEnt *)*(void **)(o))[n].delta)
#define FC(o, n) ((struct FEnt *)*(void **)(o))[n].fn((char *)(o) + ((struct FEnt *)*(void **)(o))[n].delta)

float FUN_002cb830(void *self)
{
    void *a = VC(self, 41);
    float x = FC(a, 11);
    void *b = VC(self, 41);
    return x / FC(b, 9);
}
