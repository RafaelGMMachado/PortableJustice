/* FUN_00165238 (SpellRainingArrows): devolve 1 se o ponto esta atras de algum dos 4 planos do mapa. */
struct V3 { float x, y, z; };
extern void FUN_001623d8(struct V3 *, float);
extern float FUN_00142db0(struct V3 *, struct V3 *, struct V3 *);
extern struct V3 D_005751B0[];
extern struct V3 D_00575180[];

int FUN_00165238(struct V3 *p)
{
    int i = 0;
    FUN_001623d8(p, 60.0f);
    do {
        if (FUN_00142db0(D_005751B0 + i, D_00575180 + i, p) < 0.0f)
            return 1;
        i++;
    } while (i < 4);
    return 0;
}
