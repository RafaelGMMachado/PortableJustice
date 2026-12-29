/* Leitura em fluxo dos tres canais de musica: entrega ao IOP o pedaco que acabou de chegar e pede o proximo
   ao disco para o canal que tiver ao menos meio buffer livre. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Part {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 x24;
    s32 x28;
    s32 x2c;
    s32 flags;
} Part;

typedef struct Chan {
    char name[0x14];
    s32 x14;
    s32 size;
    s32 x1c;
    s32 used;
    s32 flags;
    s32 free;
    s32 x2c;
    s32 bufSize;    /* 0x30 */
    s32 buf;        /* 0x34 */
    s32 x38;
    s32 x3c;
    s32 rate;
    Part parts[8];  /* 0x44 */
    s32 count;      /* 0x1E4 */
} Chan;

typedef struct Status { s32 a, b, c, d; } Status;
typedef struct Msg { s32 chan; s32 size; s32 b; s16 c; s16 first; } Msg;

asm(".extern D_003F7FB0, 1");
asm(".extern D_003FB060, 1");
asm(".extern D_003FB064, 4");
asm(".extern D_003FB068, 4");
asm(".extern D_003FB06C, 4");
asm(".extern D_003FB070, 4");
asm(".extern D_003FB074, 4");
extern s8 D_003F7FB0;
extern s8 D_003FB060;   /* ha leitura em andamento */
extern s32 D_003FB064;  /* canal dela */
extern s32 D_003FB068;  /* bytes da faixa atual */
extern s32 D_003FB06C;
extern s32 D_003FB070;
extern s32 D_003FB074;  /* bytes da proxima faixa */
extern Chan D_0069ACD0[];
extern Status D_00699C78[];
extern char D_003D31C8[], D_003D3258[], D_003D32A0[];

extern s32 FUN_001767c8(void);
extern s32 disc_file_list(const char *);
extern void disc_read_async(const char *, s32, s8 *, s32, s32);
extern s32 FUN_001a0e20(s32, void *, s32);
extern s32 FUN_001a1850(void);
extern void debug_print(s32, const char *, ...);

static inline s32 is_last(Chan *c) { return !(c->flags & 1); }


void stream_update_all(void)
{
    Msg m;
    s32 i;

    if (FUN_001767c8() != 0 || D_003F7FB0 == 0)
        return;
    if (D_003FB060) {
        s32 first;

        D_003FB060 = 0;
        first = D_0069ACD0[D_003FB064].x1c == D_0069ACD0[D_003FB064].x14;
        D_0069ACD0[D_003FB064].x14 += D_003FB068;
        D_0069ACD0[D_003FB064].size -= D_003FB068;
        if (D_003FB074 > 0 && (D_0069ACD0[D_003FB064].name[0]
                || (D_0069ACD0[D_003FB064].count && D_0069ACD0[D_003FB064].parts[0].name[0]))) {
            s32 n = D_003FB074;
            s32 *f;

            D_003FB074 = 0;
            f = &D_0069ACD0[D_003FB064].free;
            *f += n;
        }
        if (D_0069ACD0[D_003FB064].name[0]) {
            m.chan = D_003FB064;
            m.size = D_003FB068;
            m.b = D_003FB06C;
            m.c = D_003FB070;
            m.first = first != 0;
            if (m.chan == 1)
                debug_print(8, D_003D31C8, m.size);
            if (m.size > 0)
                FUN_001a0e20(0x40, &m, sizeof(m));
            if (D_0069ACD0[D_003FB064].size == 0 && (D_0069ACD0[D_003FB064].flags & 1)) {
                s32 n = (D_0069ACD0[D_003FB064].rate << 1) & ~0x7FF;

                D_0069ACD0[D_003FB064].x14 = D_0069ACD0[D_003FB064].x1c + n;
                D_0069ACD0[D_003FB064].size = D_0069ACD0[D_003FB064].used - n;
            }
        }
    }
    if (FUN_001a1850() != 0)
        return;
    for (i = 0; i < 3; i++) {
        s32 pos, n;
        Chan *c;

        if (D_0069ACD0[i].buf == 0)
            continue;
        c = &D_0069ACD0[i];
        pos = (D_00699C78[i].a + c->free) % c->bufSize;
        n = c->bufSize
            - (pos - D_00699C78[i].b + c->bufSize) % c->bufSize;
        n -= 0x800;
        if (n < D_0069ACD0[i].bufSize >> 1)
            continue;
        if (c->bufSize - pos < n)
            n = c->bufSize - pos;
        n &= ~0x7FF;
        if (n <= 0)
            continue;
        if (c->name[0] && c->size > 0 && disc_file_list(c->name)) {
            if (c->size < n)
                n = c->size;
            debug_print(8, D_003D3258, i, n >> 10, c->name, c->x14 >> 10, pos >> 10);
            disc_read_async(c->name, c->buf + pos, &D_003F7FB0, (n + 0x7FF) & ~0x7FF,
                         c->x14);
            D_003FB060 = 1;
            D_003FB064 = i;
            D_003FB068 = n;
            D_003FB06C = c->x38;
            D_003FB070 = c->x3c;
            D_003FB074 = 0;
            return;
        }
        if (is_last(c) && c->count > 0 && c->parts[0].name[0]
                && c->parts[0].size > 0 && disc_file_list(c->parts[0].name)) {
            if (c->parts[0].size < n)
                n = c->parts[0].size;
            debug_print(8, D_003D32A0, c->x38, n >> 10, c->parts[0].name,
                         c->parts[0].x14 >> 10, pos >> 10);
            disc_read_async(c->parts[0].name, c->buf + pos, &D_003F7FB0,
                         (n + 0x7FF) & ~0x7FF, c->parts[0].x14);
            c->parts[0].x14 += n;
            c->parts[0].size -= n;
            D_003FB060 = 1;
            D_003FB064 = i;
            D_003FB068 = 0;
            D_003FB06C = c->x38;
            D_003FB070 = c->x3c;
            D_003FB074 = n;
            return;
        }
    }
}
