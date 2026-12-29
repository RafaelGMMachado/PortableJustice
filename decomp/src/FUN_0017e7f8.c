/* FUN_0017e7f8: percorre os vértices marcados de um modelo, transforma a normal e, se virada para a câmera, a posição */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[4][3]; } Mtx;
typedef struct Vert {
    s8 id;
    s16 x, y, z;
    s8 nx, ny, nz;
    s8 pad[4];
    s8 bone;
} Vert;
typedef struct Model {
    u8 pad0[0x48];
    u16 flags;
    u8 pad4a[0x14];
    u16 first;
} Model;

extern Mtx D_006BC800;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mtx *);
extern void FUN_00107ef8(void *, s32, Mtx *);
extern void FUN_001427d0(V3 *, Mtx *, V3 *);
extern void FUN_00142640(V3 *, Mtx *, V3 *);

void FUN_0017e7f8(Model *model, void *skel, Mtx *world)
{
    Mtx m;
    V3 n;
    V3 p;
    Vert *v;

    if (model->flags & 0x40) {
        v = (Vert *)model + model->first;
        lib_memset(&m, 0, sizeof(m));
        FUN_00140fb0(&m);
        while (v->id != -1) {
            n.x = v->nx * 0.0078125f;
            n.y = v->ny * 0.0078125f;
            n.z = v->nz * 0.0078125f;
            if (skel) {
                FUN_00107ef8(skel, v->bone, &m);
                FUN_001427d0(&n, &m, &n);
            }
            FUN_001427d0(&n, world, &n);
            if (!(n.x * D_006BC800.m[0][2] + n.y * D_006BC800.m[1][2] + n.z * D_006BC800.m[2][2] < 0.0f)) {
                p.x = v->x * 0.0625f;
                p.y = v->y * 0.0625f;
                p.z = v->z * 0.0625f;
                if (skel)
                    FUN_00142640(&p, &m, &p);
                FUN_00142640(&p, world, &p);
            }
            v++;
        }
    }
}
