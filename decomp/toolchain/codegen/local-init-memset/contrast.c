/* local-init-memset (contraste): FUN_00188d68 com inicializador {0, 0, 0}; o cc1 chama memset. Nao casa. */
typedef struct V3 { float x, y, z; } V3;
extern float FUN_00188c88(int a);

V3 FUN_00188d68(int r)
{
    V3 v = {0.0f, 0.0f, 0.0f};
    do {
        v.x = 2.0f * FUN_00188c88(r) - 1.0f;
        v.y = 2.0f * FUN_00188c88(r) - 1.0f;
        v.z = 2.0f * FUN_00188c88(r) - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
    return v;
}
