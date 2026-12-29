/* FUN_001b6ee0: atende a fila circular de 128 pedidos de caminho (D_006BD750), enquanto houver tempo no
 * quadro: prepara a grade e o filtro de celulas do pedido atual e continua a busca com FUN_001b6540.
 * O dono do pedido e avisado pela entrada 0xE8 da vtable. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F857C, 1");
asm(".extern D_003F8580, 4");
asm(".extern D_003F8584, 4");
asm(".extern D_003F8588, 4");
asm(".extern D_003F858C, 4");
asm(".extern D_003F8590, 4");
asm(".extern D_003FB140, 4");
#include "../include/common.h"
#include "../include/ee_float.h"

#ifdef __mips__
#define T0_COUNT (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10000000) /* contador do timer 0 do EE */
#else
extern u32 frame_timer(void);
#define T0_COUNT frame_timer()
#endif

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pt { s32 x, y; } Pt;
typedef s32 (*Filter)(V3 *);

typedef struct VEnt { s16 d; s16 i; void (*f)(void *, s32); } VEnt;
typedef struct Owner { VEnt *vt; } Owner;
typedef struct Node { char p0[0xC]; Owner *obj; } Node;

typedef struct Grid {
    char p0[0x28];
    s32 x0;         /* 0x28 */
    s32 y0;         /* 0x2C */
    s32 w;          /* 0x30 */
    s32 h;          /* 0x34 */
    s32 *cells;     /* 0x38 */
} Grid;

typedef struct Req {
    Grid *grid;     /* 0x00 */
    V3 from;        /* 0x04 */
    V3 to;          /* 0x10 */
    f32 radius;     /* 0x1C */
    Pt *out;        /* 0x20 */
    s32 max;        /* 0x24 */
    Node *node;     /* 0x28 */
    s32 kind;       /* 0x2C */
} Req;

extern s8 D_003F857C;
extern s32 D_003F8580;
extern s32 D_003F8584;
extern s32 D_003F8588;
extern s32 D_003F858C;
extern s32 D_003F8590;
extern Filter D_003FB140;
extern f32 D_003FB160;
extern f32 D_003FB164;
extern s32 D_003FB17C;
extern f32 D_003FB180;
extern Owner *D_003FB184;
extern f32 D_003FB188;
extern Grid *D_003FB18C;
extern f32 D_003FB190;
extern Req D_006BD750[];
extern V3 D_006BEF50;
extern s32 D_006BFDB8[4][512];
extern s32 D_006C1DB8[4];

extern s32 route_search(Grid *, Filter, Pt *, s32, s32);
extern void FUN_00174ae0(Node *);
extern s32 func_001B6B90(V3 *);
extern s32 route_point_sees_goal(V3 *);
extern s32 FUN_001b6cc8(V3 *);
extern s32 route_point_is_far_or_visible(V3 *);

static inline s32 is_closed(s32 v, s32 k) { return !((v >> k) & 1); }
static inline void notify(Owner *o, s32 r)
{
    VEnt *e = &o->vt[0xE8 / 8];
    e->f((char *)o + e->d, r);
}
static inline void v3_copy(V3 *d, V3 *s) { *d = *s; }
static inline void next_req(void) { D_003F858C = (D_003F858C + 1) & 0x7F; }

void route_update(s32 force)
{
    if (!D_003F857C)
        force = 1;
    while (force || T0_COUNT < 9000) {
        if (D_003F8590) {
            s32 r = route_search(D_006BD750[D_003F858C].grid, D_003FB140, D_006BD750[D_003F858C].out,
                                 D_006BD750[D_003F858C].max, force);
            if (r == -1)
                continue;
            if (D_006BD750[D_003F858C].node) {
                Owner *o = D_006BD750[D_003F858C].node->obj;
                FUN_00174ae0(D_006BD750[D_003F858C].node);
                notify(o, r);
            }
            D_003F8590 = 0;
            next_req();
        } else {
            Grid *g;
            V3 p;
            s32 x, y, w, i;
            s32 *cells;

            if (D_003F8588 == D_003F858C)
                break;
            if (!D_006BD750[D_003F858C].node) {
                next_req();
                continue;
            }
            v3_copy(&p, &D_006BD750[D_003F858C].from);
            g = D_006BD750[D_003F858C].grid;
            p.x *= EE_CONST(1.0f / 24.0f);
            p.y *= EE_CONST(1.0f / 24.0f);
            p.x -= (f32)g->x0;
            p.y -= (f32)g->y0;
            x = (s32)(p.x + 0.5f);
            y = (s32)(p.y + 0.5f);
            if (x < 0 || y < 0 || x >= g->w || y >= g->h) {
                notify(D_006BD750[D_003F858C].node->obj, 0);
                FUN_00174ae0(D_006BD750[D_003F858C].node);
                next_req();
                continue;
            }
            w = g->w;
            cells = g->cells;
            if (D_003F8584) {
                s32 cur = 0;

                /* apaga as marcas da busca anterior a partir da celula inicial dela */
                D_006BFDB8[0][0] = D_003F8584;
                D_006C1DB8[0] = 1;
                D_006C1DB8[1] = 0;
                cells[D_003F8584] &= 0xFFFF00FF;
                {
                    s32 dir[8] = { -1 - w, -w, 1 - w, 1, w + 1, w, w - 1, -1 };

                    while (D_006C1DB8[cur]) {
                        s32 n = D_006C1DB8[cur];
                        s32 *q = D_006BFDB8[cur];
                        s32 other = cur ^ 1;
                        s32 *nq = D_006BFDB8[other];
                        s32 cnt = 0;
                        s32 j, k;

                        for (j = 0; j < n; j++) {
                            s32 c = q[j];

                            for (k = 0; k < 8; k++) {
                                if (!is_closed(cells[c], k)) {
                                    if (cells[c + dir[k]] & 0xFF00) {
                                        cells[c + dir[k]] &= 0xFFFF00FF;
                                        nq[cnt++] = c + dir[k];
                                    }
                                }
                            }
                            if (cnt > 496)
                                break;
                        }
                        D_006C1DB8[other] = cnt;
                        cur = other;
                    }
                }
            }
            for (i = 0; i < 4; i++)
                D_006C1DB8[i] = 0;
            D_003F8580 = 0;
            D_006C1DB8[0] = 1;
            D_003F8584 = y * w + x;
            D_006BFDB8[0][0] = D_003F8584;
            cells[D_003F8584] |= 0xF00;
            D_003FB17C = 0;
            D_003F8590 = 1;
            switch (D_006BD750[D_003F858C].kind) {
            case 0:
                D_003FB160 = D_006BD750[D_003F858C].to.x;
                D_003FB164 = D_006BD750[D_003F858C].to.y;
                D_003FB180 = D_006BD750[D_003F858C].radius * D_006BD750[D_003F858C].radius;
                D_003FB140 = func_001B6B90;
                break;
            case 1:
                v3_copy(&D_006BEF50, &D_006BD750[D_003F858C].to);
                D_003FB184 = D_006BD750[D_003F858C].node->obj;
                D_003FB188 = D_006BD750[D_003F858C].from.z;
                D_003FB18C = D_006BD750[D_003F858C].grid;
                D_003FB190 = D_006BD750[D_003F858C].radius * D_006BD750[D_003F858C].radius;
                D_003FB140 = route_point_sees_goal;
                break;
            case 2:
                v3_copy(&D_006BEF50, &D_006BD750[D_003F858C].to);
                D_003FB184 = D_006BD750[D_003F858C].node->obj;
                D_003FB188 = D_006BD750[D_003F858C].from.z;
                D_003FB18C = D_006BD750[D_003F858C].grid;
                D_003FB190 = D_006BD750[D_003F858C].radius * D_006BD750[D_003F858C].radius;
                D_003FB140 = FUN_001b6cc8;
                break;
            case 3:
                v3_copy(&D_006BEF50, &D_006BD750[D_003F858C].to);
                D_003FB184 = D_006BD750[D_003F858C].node->obj;
                D_003FB188 = D_006BD750[D_003F858C].from.z;
                D_003FB18C = D_006BD750[D_003F858C].grid;
                D_003FB190 = D_006BD750[D_003F858C].radius * D_006BD750[D_003F858C].radius;
                D_003FB140 = route_point_is_far_or_visible;
                break;
            }
        }
    }
}
