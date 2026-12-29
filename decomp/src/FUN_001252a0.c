/* FUN_001252a0: monta o objeto temporario e o desenha no modo dado. Nomes sao hipoteses. */
typedef int s32; typedef float f32;

typedef struct Tmp { s32 w[4]; } Tmp;

extern void FUN_00124568(Tmp *, void *, void *, void *);
extern void FUN_00124920(Tmp *, s32);
extern void FUN_00124be0(Tmp *, f32);

void FUN_001252a0(void *a, void *b, void *c, s32 mode) {
    Tmp t;

    FUN_00124568(&t, a, b, c);
    switch (mode) {
    case 0:
        FUN_00124be0(&t, 0.5f);
        break;
    case 1:
        FUN_00124920(&t, 1);
        break;
    case 2:
        FUN_00124be0(&t, 1.0f);
        break;
    case 3:
        FUN_00124920(&t, 3);
        break;
    }
}
