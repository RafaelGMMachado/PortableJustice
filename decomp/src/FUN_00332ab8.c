typedef struct Matrix { float a, b, c, d, tx, ty; } Matrix;
typedef struct Cor { float v[8]; int f20; } Cor;
typedef struct Self { char pad[0x94]; void *f94; char pad2[0x1C]; int fB4; } Self;
Matrix *FUN_00329640(Matrix *);
Cor *FUN_00327c50(Cor *);
Matrix *FUN_0033b300(void *, Matrix *);
Cor *FUN_0033b488(void *, Cor *);
void FUN_00328aa0(Self *, Matrix *, Cor *);

void FUN_00332ab8(Self *self) {
    if (self->fB4) {
        Matrix m;
        Cor c;
        Matrix *pm;

        FUN_00329640(&m);
        FUN_00327c50(&c);
        pm = FUN_0033b300(self->f94, &m);
        FUN_00328aa0(self, pm, FUN_0033b488(self->f94, &c));
    }
}
