typedef struct VtE { short d; short pad; void (*fn)(void *, int); } VtE;
typedef struct Obj { VtE *vt; } Obj;
extern char D_003E7C48[];
void FUN_00184030(char *name, Obj **out, int max);

void FUN_002df3f0(void *self, int ligado) {
    Obj *list[32];
    Obj **p;
    int b = ligado != 0;

    FUN_00184030(D_003E7C48, list, 32);
    p = list;
    while (*p != 0) {
        Obj *o = *p++;
        o->vt[34].fn((char *)o + o->vt[34].d, b);
    }
}
