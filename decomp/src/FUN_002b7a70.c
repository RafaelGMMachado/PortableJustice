struct V3 { float x, y, z; };
struct M { int pad; float w1, w2, w3; };
extern int FUN_00188fc8(void *);
extern void FUN_00181ce8(void *);

void FUN_002b7a70(struct M *m, void *obj, struct V3 *v)
{
    *(struct V3 *)&m->w1 = *v;
    if (m->w1 != 0.0f || m->w2 != 0.0f || m->w3 != 0.0f) {
        if (FUN_00188fc8(obj) & 0x80)
            FUN_00181ce8(obj);
    }
}
