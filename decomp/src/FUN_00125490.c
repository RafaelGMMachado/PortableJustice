typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Timer {
    int start;
    float len;
} Timer;

typedef struct Obj {
    char pad0[8];
    char *vt;
    float fC;
    Timer timer;
    V3 f18;
    V3 f24;
    int f30;
    int f34;
} Obj;

extern char D_003B4D00[];
/* O construtor base ignora o segundo argumento (já está em a1; não gera código). */
extern void FUN_0011b358(void *, int);
extern void FUN_003837c8(Timer *, float);

Obj *FUN_00125490(Obj *self, int a1, V3 a, V3 b)
{
    FUN_0011b358(self, a1);
    self->vt = D_003B4D00;
    self->fC = 6.0f;
    FUN_003837c8(&self->timer, 0.0f);
    self->f18 = a;
    self->f24 = b;
    self->f34 = -1;
    self->f30 = 0;
    return self;
}
