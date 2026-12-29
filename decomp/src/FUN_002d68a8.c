typedef struct V3 { float x, y, z; } V3;
struct VEnt { short delta; short index; V3 *(*fn)(void *); };
typedef struct Self { struct VEnt *vt; char pad[0x500]; int f504; int f508; char pad2[8]; int f514; char pad3[0x40]; int f558; } Self;
void FUN_002cdbd0(Self *, int);
void FUN_00165dd8(V3 *pos, int amount);

void FUN_002d68a8(Self *self) {
    V3 pos;
    self->f514 = 0;
    self->f558 = 1;
    self->f508 = self->f504;
    self->f504 = 0xC;
    FUN_002cdbd0(self, 3);
    pos = *self->vt[1].fn((char *)self + self->vt[1].delta);
    FUN_00165dd8(&pos, 1000);
}
