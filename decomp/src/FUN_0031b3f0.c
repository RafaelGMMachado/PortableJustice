/* FUN_0031b3f0: transforma a malha em blocos de 4 vertices e encadeia os pacotes por grupo (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Vtx { char raw[0x30]; } Vtx;
typedef struct Mtx { char raw[0x30]; } Mtx;
typedef struct Packet { char raw[0x30]; } Packet;
typedef struct Quad { void *p[4]; } Quad;

typedef struct Self {
    Mtx group[16];              /* 0x000 */
    Mtx view;                   /* 0x300 */
    char p330[0x39C - 0x330];
    Vtx *verts;                 /* 0x39C */
    char p3A0[0x3A8 - 0x3A0];
    u32 width;                  /* 0x3A8 */
    u32 height;                 /* 0x3AC */
    u32 groups;                 /* 0x3B0 */
} Self;

extern void lib_memset(void *dst, s32 v, s32 size);
extern void FUN_00142708(Mtx *dst, Mtx *src);
extern void vu0_load_matrix(Mtx *m);
extern void FUN_0039ed68(Packet *p);
extern void vu0_store_group_matrix(Mtx *m, s32 reg);
extern void vu0_start_strip(Vtx *a, Vtx *b, Vtx *c, Vtx *d, s32 base, s32 stride);
extern void FUN_0031b000(Vtx *a, Vtx *b, Vtx *c, Vtx *d, s32 stride, void *out);
extern void FUN_0031b0a8(void *tmp, u32 groups, void *rows, s32 *counts, Vtx *a, Vtx *b, Vtx *c, Vtx *d);
extern void FUN_0031b278(u32 group);
extern void FUN_0031b2e0(Quad *cur, Quad *prev);

static inline void clear_view(Mtx *view)
{
    lib_memset(view, 0, sizeof(*view));
}

void FUN_0031b3f0(Self *self)
{
    void *rows[16][0x110];
    s32 counts[16];
    Mtx view;
    Packet end;
    Quad head;
    Quad tail;
    char tmp[0x100];
    Quad *cur;
    Quad *prev;
    u32 i;
    u32 k;
    u32 j;
    u32 total;
    s32 c;

    if (self->groups == 0)
        return;
    lib_memset(counts, 0, sizeof(counts));
    k = 0;
    clear_view(&view);
    FUN_00142708(&view, &self->view);
    vu0_load_matrix(&view);
    FUN_0039ed68(&end);
    /* asm vazio, sem codigo: faz os stores de tail esperarem a leitura de groups, como no jogo. */
    asm("" : "=m"(tail) : "m"(self->groups));
    tail.p[0] = &end;
    tail.p[1] = &end;
    tail.p[2] = &end;
    tail.p[3] = &end;
    head = tail;
    for (; k < self->groups; k++)
        vu0_store_group_matrix(&self->group[k], k * 9);
    vu0_start_strip(&self->verts[0], &self->verts[1], &self->verts[2], &self->verts[3], self->groups * 9, 0x90);
    for (j = 4; j < self->width * self->height - 4; j += 4) {
        FUN_0031b000(&self->verts[j], &self->verts[j + 1], &self->verts[j + 2], &self->verts[j + 3], 0x90, tmp);
        FUN_0031b0a8(tmp, self->groups, rows, counts, &self->verts[j - 4], &self->verts[j - 3], &self->verts[j - 2],
                     &self->verts[j - 1]);
    }
    total = self->width * self->height;
    FUN_0031b000(&self->verts[0], &self->verts[1], &self->verts[2], &self->verts[3], 0x90, tmp);
    FUN_0031b0a8(tmp, self->groups, rows, counts, &self->verts[total - 4], &self->verts[total - 3],
                 &self->verts[total - 2], &self->verts[total - 1]);
    prev = &head;
    cur = &head;
    for (i = 0; i < self->groups; i++) {
        FUN_0031b278(i);
        for (c = counts[i] - 1; c >= 3; c -= 4) {
            cur = (Quad *)&rows[i][c - 3];
            FUN_0031b2e0(cur, prev);
            prev = cur;
        }
        if (c >= 0) {
            Quad last;

            last.p[0] = rows[i][0];
            last.p[1] = c > 0 ? rows[i][1] : last.p[0];
            last.p[3] = last.p[2] = c >= 2 ? rows[i][2] : last.p[1];
            FUN_0031b2e0(&last, prev);
            cur = &head;
            tail.p[0] = last.p[0];
            tail.p[1] = last.p[1];
            tail.p[2] = last.p[2];
            tail.p[3] = last.p[3];
            prev = &tail;
        }
    }
    FUN_0031b2e0(cur, prev);
}
