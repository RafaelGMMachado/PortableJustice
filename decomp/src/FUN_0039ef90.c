/* FUN_0039ef90: le da VU0 os dois vertices resultantes (posicao, normal/uv e cor) do buffer atual. Nomes sao hipoteses. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef float f32;

typedef struct IV4 { s32 x, y, z, w; } __attribute__((aligned(16))) IV4;
typedef struct U16x3 { u16 x, y, z; } U16x3;
typedef struct U8x3 { u8 x, y, z; } U8x3;
typedef struct FV4 { f32 x, y, z, w; } FV4;
typedef struct Vert {
    FV4 pos;
    char pad10[0xC];
    U16x3 uv;    /* 0x1C */
    U8x3 color;  /* 0x22 */
} Vert;

asm(".extern D_003F9E98, 4");
extern s32 D_003F9E98;

#if defined(__mips__)
#define SQC2(n, m) asm volatile("sqc2 $vf" #n ",%0" : "=m"(m))
#else
/* Os registradores da VU0 ainda nao tem versao nativa: fora do EE a chamada vai para um simbolo que
 * nao existe, para o port parar na ligacao em vez de errar calado. */
extern void FUN_0039ef90_vu0_sem_versao_nativa(s32 reg, void *dst);
#define SQC2(n, m) FUN_0039ef90_vu0_sem_versao_nativa((n), &(m))
#endif

void FUN_0039ef90(Vert *a, Vert *b) {
    IV4 ca, cb, ua, ub;

    if (D_003F9E98 == 0) {
        SQC2(1, ua);
        SQC2(2, ub);
        SQC2(3, a->pos);
        SQC2(4, b->pos);
        SQC2(5, ca);
        SQC2(6, cb);
    } else {
        SQC2(7, ua);
        SQC2(8, ub);
        SQC2(9, a->pos);
        SQC2(10, b->pos);
        SQC2(11, ca);
        SQC2(12, cb);
    }
    {
        IV4 *pua = &ua, *pub = &ub, *pca = &ca, *pcb = &cb;

        a->uv.x = pua->x;
        a->uv.y = pua->y;
        a->uv.z = pua->z;
        b->uv.x = pub->x;
        b->uv.y = pub->y;
        b->uv.z = pub->z;
        a->color.x = pca->x;
        a->color.y = pca->y;
        a->color.z = pca->z;
        b->color.x = pcb->x;
        b->color.y = pcb->y;
        b->color.z = pcb->z;
    }
}
