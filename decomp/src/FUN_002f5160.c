struct V3 { float x, y, z; };
struct VEntry {
    short delta;
    short index;
    struct V3 *(*fn)(void *);
};
struct Obj { struct VEntry *vt; };
struct P { char pad[0x70]; int f70; };
struct S {
    char pad0[0x488];
    int f488;
    int f48C;
    int f490;
    char pad494[0xC];
    int f4A0;
    char pad4A4[0x48];
    struct V3 a;
    struct V3 b;
    struct V3 c;
    int pad510;
    int f514;
    char pad518[0x38];
    struct P *f550;
};
extern char D_003E8D78[];
extern char D_003E8D90[];
extern void FUN_002cae10(struct S *, char *);
extern void FUN_002cc608(struct S *);
extern struct Obj *FUN_002ca6c8(struct S *);
extern void FUN_002f33a8(char *);

void FUN_002f5160(struct S *s)
{
    struct V3 z;
    int n;
    s->f490 = 0;
    s->f488 = 5;
    FUN_002cae10(s, D_003E8D78);
    z.x = 0;
    z.y = 0;
    z.z = 0;
    s->a = z;
    FUN_002cc608(s);
    s->f550->f70 = 0;
    {
        struct Obj *o = FUN_002ca6c8(s);
        s->b = *o->vt[1].fn((char *)o + o->vt[1].delta);
    }
    {
        struct Obj *o = FUN_002ca6c8(s);
        s->c = *o->vt[1].fn((char *)o + o->vt[1].delta);
    }
    n = s->f514 + 1;
    s->f514 = n;
    if (s->f4A0 == 1 && n == s->f4A0)
        FUN_002f33a8(D_003E8D90);
}
