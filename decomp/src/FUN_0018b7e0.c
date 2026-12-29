/* FUN_0018b7e0: emite uma partícula (-Os -G8). CASADA: 317/317 palavras (probe_compile contra o ELF).
 * O que fez casar:
 *  - lista livre como campo de struct (Pool D_003FAFA4) e o relógio D_003FAFA8 como u16 escalar separado:
 *    assim a lista é relida a cada acesso e sai com lui/%lo em vez de gp, como no original;
 *  - bloco de partículas por ponteiro intermediário (blk = D_00616C00[bloco]; q = &blk[g->used++]);
 *  - count lido como ((s32 *)e)[2] (como o group, *(s32 *)e): com e->count o load sai antes;
 *  - velocidade em escalares vx/vy/vz antes do if; no if, nz separado e frames * 32 inteiro;
 *  - JLH_KEEP_REG(vz) (asm vazio) no início (não gera instrução): só dá a vz uma referência a mais, para o
 *    alocador global (prioridade floor_log2(refs)*refs/vida) pôr vz em $f10 e vy em $f11 como no
 *    original. Sem ele ficam 7 diferenças (vy/vz trocados). O vz ainda não tem valor ali; o asm é vazio.
 */
#include "../include/function_names.h"
asm(".extern D_003F7E9C, 4");
asm(".extern D_003F7EA0, 4");
asm(".extern D_003F7EA4, 4");
asm(".extern D_003F7EA8, 4");

/* Só para o alocador de registradores do SN gcc 2.95: dá ao valor uma referência a mais (não gera
 * instrução). No host o asm é neutralizado (host_check.h) e o macro some. */
#define JLH_KEEP_REG(v) asm("" : : "f"(v))

typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct { f32 x, y, z; } Vec3;
typedef struct Block { struct Block *next; } Block;

typedef struct {
    s32 group;      /* 0x00 */
    u16 unk4;       /* 0x04 */
    u16 pad6;
    s32 count;      /* 0x08 */
    s32 unkC;
    s32 cost;       /* 0x10 */
    s32 pad14[3];
    f32 gravity;    /* 0x20 */
} Emitter;

typedef struct {
    Block *head;    /* 0x00 */
    Block *tail;    /* 0x04 */
    s32 unk8;
    s32 used;       /* 0x0C */
} Group;

typedef struct {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
    u16 vx, vy, vz; /* 0x08 */
    u16 unkE;       /* 0x0E */
} Particle;

/* Lista livre de blocos: precisa ser campo de struct (relÃª a cada acesso, como o original). */
typedef struct { Block *free; } Pool;

extern s32 D_003F7278;
extern Group *D_003F7E9C;
extern s32 D_003F7EA0;
extern s32 D_003F7EA4;
extern s32 D_003F7EA8;
extern Pool D_003FAFA4;
extern u16 D_003FAFA8;
extern Block D_00616AF8[];
extern Particle D_00616C00[][256];

void FUN_00142640(Vec3 *out, s32 matrix, Vec3 *in);
s32 FUN_001c5090(Vec3 *pos, f32 radius);
s32 FUN_00191e40(void);
void FUN_00191e88(Emitter *e);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 frand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)((u32)D_003F7278 >> 16) * (1.0f / 65536.0f);
}

static inline const s32 *smin(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline const s32 *smax(const s32 *a, const s32 *b) { return *a < *b ? b : a; }
static inline u16 clamp16(s32 v, s32 hi, s32 lo) { return *smax(smin(&v, &hi), &lo); }

void particle_add(Emitter *e, Vec3 *pos, Vec3 *vel, f32 age)
{
    Vec3 world;
    Vec3 v;
    Vec3 p;
    Group *g;
    Particle *q;
    Particle *blk;
    f32 vx, vy, vz;

    JLH_KEEP_REG(vz);
    world = *pos;
    if (D_003F7EA0 != 0) {
        FUN_00142640(&world, D_003F7EA0 + 0x1000, &world);
    }
    if (D_003F7EA8 != 0 && FUN_001c5090(&world, -60.0f) != 0) {
        return;
    }
    if (1.0f - fmin_s(1.0f, (f32)D_003F7EA4 / 1000.0f) < frand()) {
        return;
    }
    D_003F7EA4 += 1;
    D_003F7EA4 += e->cost;

    g = &D_003F7E9C[*(s32 *)e];
    /* count lido por ponteiro s32 (como o group): com e->count o load sai antes do de group */
    if (((s32 *)e)[2] == 0 && FUN_00191e40() == 0) {
        return;
    }
    if (g->used == 0x101) {
        if (D_003FAFA4.free == 0) {
            return;
        }
        if (g->tail != 0) {
            g->tail->next = D_003FAFA4.free;
        }
        g->tail = D_003FAFA4.free;
        D_003FAFA4.free = D_003FAFA4.free->next;
        if (g->head == 0) {
            g->head = g->tail;
        }
        g->used = 1;
    }
    if (e->count == 0) {
        FUN_00191e88(e);
    }

    blk = D_00616C00[g->tail - D_00616AF8];
    q = &blk[g->used++];
    if ((g->used & 0x1F) == 0x1F) {
        g->used += 2;
    }
    e->count++;
    q->unkE = e->unk4 << 2;

    v = *vel;
    vx = v.x;
    vy = v.y;
    vz = v.z;
    if (age > 0.0f) {
        s32 frames = (s32)(age * 60.0f);
        f32 fr = (f32)frames;
        f32 step = fr * 0.0625f;
        f32 nz;

        p.x = pos->x - vx * step;
        p.y = pos->y - vy * step;
        nz = vz - (f32)(frames * 32) * e->gravity;
        p.z = pos->z - nz * step - e->gravity * fr * fr;
        q->time = D_003FAFA8 - frames;
        q->x = (s32)p.x;
        q->y = (s32)p.y;
        q->z = (s32)p.z;
        q->vx = clamp16((s32)(vx * 256.0f), 0x7FFF, -0x7FFF);
        q->vy = clamp16((s32)(vy * 256.0f), 0x7FFF, -0x7FFF);
        q->vz = clamp16((s32)(nz * 256.0f), 0x7FFF, -0x7FFF);
    } else {
        q->time = D_003FAFA8;
        q->x = (s32)pos->x;
        q->y = (s32)pos->y;
        q->z = (s32)pos->z;
        q->vx = clamp16((s32)(vx * 256.0f), 0x7FFF, -0x7FFF);
        q->vy = clamp16((s32)(vy * 256.0f), 0x7FFF, -0x7FFF);
        q->vz = clamp16((s32)(vz * 256.0f), 0x7FFF, -0x7FFF);
    }
}
