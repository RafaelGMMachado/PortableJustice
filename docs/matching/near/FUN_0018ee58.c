struct V3 { float x, y, z; };
struct Tgt { char pad[0x40D]; char f40d; char pad2; char f40f; };
struct Ent {
    char pad[0x700];
    struct V3 a;
    struct V3 b;
    int padb[2];
    struct Tgt *t0;
    struct Tgt *t1;
    int f728;
    char f72c;
    char pad2[3];
    int f730;
};
extern struct Ent D_006048D8[];
asm(".extern D_003F736C, 4");
extern int D_003F736C;

void FUN_0018ee58(int id, struct V3 *a, struct V3 *b, int v, int w)
{
    struct V3 la = *a;
    struct V3 lb = *b;
    if (id != 0) {
        int off = (id & 0xFF) * 0x734;
        char *base = (char *)D_006048D8;
        struct Ent *e;
        if (((struct Ent *)(base + off))->f730 == id) {
            e = (struct Ent *)(off + base);
            if (e->f72c != 0 && e->t0 != 0 && e->t1 != 0) {
                e->f728 = D_003F736C + 2;
                e->a = la;
                e->b = lb;
                e->t0->f40d = v;
                e->t1->f40d = v;
                if (w >= 0) {
                    e->t0->f40f = w >> 2;
                    e->t1->f40f = w >> 2;
                }
            }
        }
    }
}
