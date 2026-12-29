#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Acao Acao;
struct Acao {
    s32 codigo;
    u16 quadro;
    char *url;
    char *texto;
    void *valor;
    char *rotulo;
    char pad18[8];
    u16 tamanho;
    s16 salto;
    u8 flagQuadro;
    u8 flagUrl;
    Acao *ant;
    Acao *prox;
};

typedef struct Alvo Alvo;

extern char D_003EDD08[];
extern char D_003EDD30[];
extern char D_003EDD58[];
extern char D_003EDD78[];
extern char D_003EDDA0[];
extern char D_003EDDC8[];
extern char D_003EDDE8[];
extern char D_003EDE08[];
extern char D_003EDE28[];
extern char D_003EDE48[];
extern char D_003EDE70[];
extern char D_003FA2E0[];
extern void *D_003FA164;

extern void debug_print(s32, const char *, ...);
extern void lib_operator_new(void *, char *, char *, char *);
extern void FUN_0032f128(void *, char *);
extern void FUN_00332088(Alvo *, char *, s32);
extern void FUN_003321a0(Alvo *, u8);
extern void FUN_00332348(Alvo *, u16, s32);
extern void FUN_003323c8(Alvo *);
extern void FUN_003323f0(Alvo *);
extern void FUN_00333310(Alvo *, void *);
extern char *FUN_00333330(Alvo *, char *);
extern void FUN_00333350(Alvo *);
extern void FUN_00333438(Alvo *);
extern void FUN_00333550(Alvo *);
extern void FUN_00333668(Alvo *);
extern void FUN_00333780(Alvo *);
extern void FUN_003338a8(Alvo *);
extern void FUN_00333918(Alvo *);
extern void FUN_003339d8(Alvo *);
extern void FUN_00333a78(Alvo *);
extern void FUN_00333b60(Alvo *);
extern void FUN_00333c48(Alvo *);
extern void FUN_00333da8(Alvo *);
extern void FUN_00333e58(Alvo *);
extern void FUN_00333ed8(Alvo *);
extern void FUN_00334050(Alvo *);
extern void FUN_00334110(Alvo *);
extern void FUN_00334180(Alvo *);
extern void FUN_003341f0(Alvo *);
extern void FUN_00334270(Alvo *);
extern void FUN_003342c0(Alvo *);
extern void FUN_00334370(Alvo *);
extern void FUN_003343e0(Alvo *);
extern void FUN_003344a8(Alvo *);
extern void FUN_00334508(Alvo *);
extern Alvo *flash_find_movie(Alvo *, char *);
extern Alvo *FUN_00334858(Alvo *);
extern void FUN_00334898(Alvo *, u8);
extern void FUN_00334a18(Alvo *);
extern void FUN_00335240(Alvo *);
extern void FUN_00335250(Alvo *);
extern s32 lib_atoi(char *);

static inline Alvo *alvoRaiz(Alvo *clip) {
    Alvo *t = FUN_00334858(clip);
    return t ? t : clip;
}

static inline Alvo *alvoPorNome(Alvo *clip, char *nome) {
    if (nome != 0 && *nome != 0 && *nome != ' ') { Alvo *t = flash_find_movie(clip, nome); return t ? t : clip; } return clip;
}

s32 FUN_00334b58(Alvo *clip, Acao *acao) {
    Alvo *alvo = clip;
    Acao *inicio = acao;
    char buf[0x80];
    s32 soma;
    s32 salto;

    while (acao != 0) {
        switch (acao->codigo) {
        case 0x00:
            break;
        case 0x0A:
            FUN_00333438(alvo);
            break;
        case 0x0B:
            FUN_00333550(alvo);
            break;
        case 0x0C:
            FUN_00333668(alvo);
            break;
        case 0x0D:
            FUN_00333780(alvo);
            break;
        case 0x0E:
            FUN_00333c48(alvo);
            break;
        case 0x0F:
            FUN_00333918(alvo);
            break;
        case 0x10:
            FUN_00333a78(alvo);
            break;
        case 0x11:
            FUN_00333b60(alvo);
            break;
        case 0x12:
            FUN_003339d8(alvo);
            break;
        case 0x1C:
            FUN_00333350(alvo);
            break;
        case 0x21:
            FUN_00334050(alvo);
            break;
        case 0x13:
            FUN_00334110(alvo);
            break;
        case 0x14:
            FUN_00334370(alvo);
            break;
        case 0x15:
            FUN_003343e0(alvo);
            break;
        case 0x18:
            FUN_003338a8(alvo);
            break;
        case 0x1D:
            FUN_00333ed8(alvo);
            break;
        case 0x20:
            alvo = alvoRaiz(clip);
            break;
        case 0x04:
            FUN_003323c8(alvo);
            break;
        case 0x05:
            FUN_003323f0(alvo);
            break;
        case 0x06:
            FUN_00335250(alvo);
            break;
        case 0x07:
            FUN_00335240(alvo);
            break;
        case 0x08:
            debug_print(0x40000, D_003EDD08);
            break;
        case 0x22:
            FUN_00333e58(alvo);
            break;
        case 0x23:
            FUN_00333da8(alvo);
            break;
        case 0x24:
            debug_print(0x40000, D_003EDD30);
            break;
        case 0x25:
            debug_print(0x40000, D_003EDD58);
            break;
        case 0x26:
            FUN_003341f0(alvo);
            break;
        case 0x27:
            debug_print(0x40000, D_003EDD78);
            break;
        case 0x28:
            debug_print(0x40000, D_003EDDA0);
            break;
        case 0x29:
            FUN_00334180(alvo);
            break;
        case 0x30:
            FUN_003342c0(alvo);
            break;
        case 0x31:
            debug_print(0x40000, D_003EDDC8);
            break;
        case 0x32:
            FUN_00334508(alvo);
            break;
        case 0x33:
            FUN_003344a8(alvo);
            break;
        case 0x34:
            FUN_00334270(alvo);
            break;
        case 0x35:
            debug_print(0x40000, D_003EDDE8);
            break;
        case 0x36:
            debug_print(0x40000, D_003EDE08);
            break;
        case 0x37:
            debug_print(0x40000, D_003EDE28);
            break;
        case 0x81:
            FUN_00332348(alvo, acao->quadro, 1);
            break;
        case 0x83:
            if (acao->url == 0 || *acao->url == 0) {
                FUN_0032f128(D_003FA164, acao->texto);
            } else {
                lib_operator_new(D_003FA164, acao->url, acao->texto, D_003FA2E0);
            }
            break;
        case 0x8A:
            debug_print(0x40000, D_003EDE48);
            break;
        case 0x8B:
            alvo = alvoPorNome(clip, acao->texto);
            break;
        case 0x8C:
            FUN_00332088(alvo, acao->rotulo, 1);
            break;
        case 0x8D:
            debug_print(0x40000, D_003EDE70);
            break;
        case 0x96:
            FUN_00333310(alvo, acao->valor);
            break;
        case 0x9A:
            FUN_00334898(alvo, acao->flagUrl);
            break;
        case 0x9D:
            if (lib_atoi(FUN_00333330(alvo, buf)) == 0) {
                break;
            }
        case 0x99:
            salto = acao->salto;
            soma = 0;
            if (salto > 0) {
                do {
                    acao = acao->prox;
                    soma += acao->tamanho;
                } while (soma < salto);
            } else if (salto < 0) {
                do {
                    soma -= acao->tamanho;
                    acao = acao->ant;
                } while (salto < soma);
            }
            break;
        case 0x9E:
            FUN_00334a18(alvo);
            break;
        case 0x9F:
            FUN_003321a0(alvo, acao->flagQuadro);
            break;
        }
        if (acao == 0) {
            acao = inicio;
        } else {
            acao = acao->prox;
        }
    }
    return 0;
}
