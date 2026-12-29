#include "../include/function_names.h"
#include "../include/common.h"

/* Monta os fluxos de vértice (normais s16, cores s8 e UVs) de uma grade w x h. */

typedef struct {
    u8 pad0[0x1C];
    s16 n0, n1, n2;
    s8 c0, c1, c2;
    u8 pad25;
    u16 u, v, w;
    u8 pad2C[4];
} Vtx;

typedef struct {
    u8 pad0[0x60];
    u16 count;
    u8 pad62[6];
    u8 *data;
} Mesh;

typedef struct {
    u8 pad0[0x39C];
    Vtx *verts;
    Mesh *mesh;
    u32 pad3A4;
    u32 w;
    u32 h;
} Obj;

/* Cursores de 16 bytes na pilha, regravados a cada escrita. */
typedef struct { s16 *p; s32 pad[3]; } Cur16;
typedef struct { s8 *p; s32 pad[3]; } Cur8;

static inline void put16(Cur16 *c, s32 v) { *c->p++ = v; }
static inline void put8(Cur8 *c, s32 v) { *c->p++ = v; }
static inline Vtx *vat(Obj *s, u32 x, u32 y) { return &s->verts[y * s->w + x]; }

void Cloth_PS2_v1(Obj *self)
{
    u32 w = self->w;
    s32 stride = 0;
    s32 off = w * 0xC + 0xC;
    Mesh *m;

    switch (w) {
    case 4: stride = 0xF0; break;
    case 6: stride = 0x140; break;
    case 8: stride = 0x190; break;
    case 10: stride = 0x1D0; break;
    case 12: stride = 0x220; break;
    case 14: stride = 0x270; break;
    case 16: stride = 0x2C0; break;
    }

    m = self->mesh;
    if (m != 0) {
        u32 j;
        u8 *data = m->data;

        j = 0;
        if (j < self->h - 1) {
            s32 o2 = off, o1 = 8;

            do {
                Cur16 cn;
                Cur8 cc;
                u32 i;

                cn.p = (s16 *)(data + o1);
                cc.p = (s8 *)(data + o2);
                for (i = 0; i < self->w; i++) {
                    Vtx *a = vat(self, i, j);
                    Vtx *b = vat(self, i, j + 1);

                    put16(&cn, a->n0);
                    put16(&cn, a->n1);
                    put16(&cn, a->n2);
                    put16(&cn, b->n0);
                    put16(&cn, b->n1);
                    put16(&cn, b->n2);
                    put8(&cc, a->c0);
                    put8(&cc, a->c1);
                    put8(&cc, a->c2);
                    put8(&cc, b->c0);
                    put8(&cc, b->c1);
                    put8(&cc, b->c2);
                }
                o2 += stride;
                o1 += stride;
            } while (++j < self->h - 1);
        }

        {
            Mesh *mm = self->mesh;
            u8 *p = (u8 *)mm;

            if (mm->count != 0) {
                Vtx *v;

                p += mm->count * 16;
                p += 0x14;
                for (v = self->verts; v != self->verts + self->w * self->h; ) {
                    s32 n, k;

                    p += 4;
                    n = *(u16 *)p;
                    p += 8;
                    if (n != 0) {
                        for (k = n; k != 0; k--) {
                            *(u16 *)p = v->u;
                            p += 2;
                            *(u16 *)p = v->v;
                            p += 2;
                            *(u16 *)p = v->w;
                            v++;
                            p += 4;
                        }
                    }
                    p += 4;
                }
            }
        }
    }
}
