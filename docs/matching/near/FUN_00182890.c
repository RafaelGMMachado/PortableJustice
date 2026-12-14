typedef long s64;
typedef struct { float x, y, z; } Vec3;
typedef struct VT {
    char p0[8];
    short adj;
    short pa;
    Vec3 *(*pos)(void *);
    char p10[0x18];
    short adj2;
    short pb;
    float (*rad)(void *);
} VT;
typedef struct Obj {
    VT *vt;
    char p4[8];
    float r;
} Obj;
typedef struct Node {
    struct Node *next;
    char p4[8];
    Obj *obj;
} Node;
extern Node *D_005CE970[][120];
asm(".extern D_003F7D88, 8");
extern s64 D_003F7D88;
extern s64 FUN_00188fc8(void *);

#define P(o) ((o)->vt->pos((char *)(o) + (o)->vt->adj))
#define R(o) ((o)->vt->rad((char *)(o) + (o)->vt->adj2))

void FUN_00182890(Vec3 *lo, Vec3 *hi, Obj **out, int max) {
    Vec3 a;
    Vec3 b;
    Vec3 *pa;
    Vec3 *pb;
    int n;
    int x0, x1, y0, y1, x, y;
    Node *nd;
    Obj *o;
    pa = &a;
    a = *lo;
    pb = &b;
    b = *hi;
    n = 0;
    y0 = ((int)a.y + 0x3B64) >> 8;
    y1 = ((int)pb->y + 0x3C9C) >> 8;
    x0 = ((int)a.x + 0x3B64) >> 8;
    x1 = ((int)b.x + 0x3C9C) >> 8;
    if (y0 <= -1) y0 = 0;
    if (y1 >= 0x78) y1 = 0x77;
    if (x1 >= 0x78) x1 = 0x77;
    if (x0 <= -1) x0 = 0;
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            for (nd = D_005CE970[y][x]; nd != 0; nd = nd->next) {
                o = nd->obj;
                if (o == 0) continue;
                if (FUN_00188fc8(o) & D_003F7D88) continue;
                if (FUN_00188fc8(o) & 8) continue;
                if (P(o)->x + R(o) < pa->x) continue;
                if (pb->x < P(o)->x - R(o)) continue;
                if (P(o)->y + R(o) < pa->y) continue;
                if (pb->y < P(o)->y - R(o)) continue;
                if (pb->z < P(o)->z) continue;
                if (P(o)->z + o->r < pa->z) continue;
                if (n >= max - 1) goto done;
                out[n++] = o;
            }
        }
    }
done:
    out[n] = 0;
}
