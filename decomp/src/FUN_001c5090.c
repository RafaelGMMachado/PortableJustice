struct V3 { float x, y, z; };
extern void FUN_001623d8(struct V3 *, float);
extern float FUN_00142db0(struct V3 *, struct V3 *, struct V3 *);
extern struct V3 D_005751B0[];
extern struct V3 D_00575180[];

int FUN_001c5090(struct V3 *p, float dist)
{
    int i = 0;
    FUN_001623d8(p, dist);
    do {
        if (FUN_00142db0(D_005751B0 + i, D_00575180 + i, p) < 0.0f)
            return 1;
        i++;
    } while (i < 4);
    return 0;
}
