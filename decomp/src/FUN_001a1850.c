/* Atualiza os tres canais de musica: pede o estado, e quando a faixa atual acabou puxa a proxima da
   fila e manda tocar. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Part {
    char name[0x14];
    s32 x14, x18, x1C, x20, x24, x28, x2C;
    s32 flags;              /* 0x30 */
} Part;

typedef struct Queue { Part parts[8]; s32 count; } Queue;

typedef struct Channel {
    char name[0x14];
    s32 x14, x18, x1C, x20;
    s32 flags;              /* 0x24 */
    s32 pending;            /* 0x28 */
    s32 x2C, x30, x34;
    s32 x38, x3C, x40;
    Queue q;                /* 0x44 */
} Channel;

typedef struct Status { s32 a, b, c, d; } Status;
typedef struct Msg { s32 channel; s32 a; s32 b; s16 c; s16 d; } Msg;

extern s32 D_0069B2C0[];
extern Status D_00699C78[];
extern Channel D_0069ACD0[];
extern char D_003D3190[];
/* A fila do canal i vista por si so: e D_0069ACD0[i].q. */
extern union { Queue q; char stride[0x1E8]; } D_0069AD14[];

s32 FUN_001a0e20(s32 cmd, void *msg, s32 size);
void debug_print(s32 level, const char *fmt, ...);
char *lib_strcpy(char *dst, const char *src);

static inline s32 cnt(s32 i)
{
    return D_0069AD14[i].q.count;
}

static inline void poll(void)
{
    s32 i;

    FUN_001a0e20(0x50, 0, 0);
    for (i = 0; i < 3; i++) {
        D_00699C78[i].a = D_0069B2C0[i * 4];
        D_00699C78[i].b = D_0069B2C0[i * 4 + 1];
        D_00699C78[i].c = D_0069B2C0[i * 4 + 2];
        D_00699C78[i].d = D_0069B2C0[i * 4 + 3];
    }
}

s32 FUN_001a1850(void)
{
    Msg msg;
    Part part;
    s32 i, j;
    s32 changed;

    poll();
    changed = 0;
    for (i = 0; i < 3; i++) {
        if (D_0069ACD0[i].q.count == 0)
            continue;
        if ((D_0069ACD0[i].q.parts[0].flags & 4) && D_0069ACD0[i].x18 != 0)
            continue;
        if (D_0069ACD0[i].q.parts[0].flags & 8)
            continue;
        if (D_0069ACD0[i].q.parts[0].flags & 2) {
            if (D_00699C78[i].c != 0) {
                msg.channel = i;
                msg.a = 0;
                FUN_001a0e20(0x70, &msg, sizeof(msg));
                continue;
            }
            msg.channel = i;
            FUN_001a0e20(0x60, &msg, sizeof(msg));
        }
        part = D_0069AD14[i].q.parts[0];
        for (j = 0; j < cnt(i) - 1; j++)
            D_0069AD14[i].q.parts[j] = (D_0069AD14[i].q.parts + 1)[j];
        D_0069ACD0[i].q.count--;
        lib_strcpy(D_0069ACD0[i].name, part.name);
        D_0069ACD0[i].flags = part.flags;
        D_0069ACD0[i].x14 = part.x14;
        D_0069ACD0[i].x1C = part.x1C;
        D_0069ACD0[i].x20 = part.x20;
        D_0069ACD0[i].x18 = part.x18;
        D_0069ACD0[i].x38 = part.x24;
        D_0069ACD0[i].x40 = part.x2C;
        D_0069ACD0[i].x3C = part.x28;
        D_0069ACD0[i].x2C = D_00699C78[i].a;
        msg.channel = i;
        msg.a = 0x3FFF;
        FUN_001a0e20(0x70, &msg, sizeof(msg));
        if (D_0069ACD0[i].pending != 0) {
            msg.channel = i;
            msg.a = D_0069ACD0[i].pending;
            msg.b = D_0069ACD0[i].x38;
            msg.c = D_0069ACD0[i].x3C;
            msg.d = 1;
            debug_print(8, D_003D3190, D_0069ACD0[i].pending >> 10);
            FUN_001a0e20(0x40, &msg, sizeof(msg));
            D_0069ACD0[i].pending = 0;
        }
        changed = 1;
    }
    return changed;
}
