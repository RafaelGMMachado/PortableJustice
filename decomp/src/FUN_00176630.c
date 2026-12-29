/* Começa a ler do disco um trecho de um arquivo (setor do nome + offset / 2048). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;

typedef struct { s32 state; s32 a; s32 b; void *c; } Request;   /* 0x005B6178: estado, setor, setores, destino */

asm(".extern D_003F7BC0, 1");
extern Request D_005B6178;
extern s8 D_003F7BC0;
extern s8 *D_003FADFC;
extern char D_003D0400[];

extern void FUN_001767f8(void);
extern void FUN_00350a48(const char *, ...);
extern void FUN_00175df0(void);
extern s32 disc_find_file(const char *name, s32 *lsn, s32 *size, s32);
#ifdef __mips__
extern void FUN_00118290(s32, const char *);
#else /* os argumentos a mais ficam nos registradores e o chamado não os lê */
extern void FUN_00118290(void);
#define FUN_00118290(a, b) FUN_00118290()
#endif

void disc_read_start(const char *name, void *dst, s8 *done, s32 size, s32 offset)
{
    s32 lsn, total;
    s32 found;

    FUN_001767f8();
    found = disc_find_file(name, &lsn, &total, 0);
    if (found == 0) {
        FUN_00118290(1, name);
        FUN_00350a48(D_003D0400, name);
        *(s32 *)0 = 2;   /* trava de propósito */
        return;
    }
    if (size == 0)
        size = total;
    D_003FADFC = done;
    *done = 0;
    D_005B6178.state = 1;
    D_005B6178.a = lsn + (offset >> 11);
    D_005B6178.b = (size + 0x7FF) >> 11;
    D_005B6178.c = dst;
    FUN_00175df0();
    D_003F7BC0 = 1;
}
