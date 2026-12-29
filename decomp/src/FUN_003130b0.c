struct VEnt { short delta; short index; void *(*fn)(void *); };
struct VEntF { short delta; short index; float (*fn)(void *); };
typedef struct Obj { struct VEntF *vt; } Obj;
typedef struct Self {
    struct VEnt *vt;
    char pad[0x484];
    int f488;
    char pad48c[0x20];
    int f4AC;
    int f4B0;
    int pad4b4;
    int f4B8;
    char pad4bc[0x24];
    char sub[4];
} Self;
extern float D_003F9E04;
asm(".extern D_003F9E04, 4");
void FUN_003113c8(void *, Self *);

void FUN_003130b0(Self *self) {
    Obj *o;

    FUN_003113c8(self->sub, self);
    self->f4AC = self->f4B0;
    self->f4B0 = 1;
    self->f488 = 0;
    self->f4B8 = 0;
    o = self->vt[41].fn((char *)self + self->vt[41].delta);
    D_003F9E04 = o->vt[9].fn((char *)o + o->vt[9].delta) * 0.25f;
}
