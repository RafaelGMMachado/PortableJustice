/*
 * amx_BrowseRelocate (Small/Pawn, amx.c da CompuPhase): percorre o codigo do script, troca cada opcode
 * pelo endereco do rotulo no interpretador e torna absolutos os destinos de desvio.
 */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef s32 cell;
typedef u32 ucell;
#define PACKED __attribute__((packed))

typedef struct AMX_ {
    u8 *base PACKED;             /* 0x00 */
    u8 *data PACKED;             /* 0x04 */
    void *callback PACKED;       /* 0x08 */
    s32 (*debug)(struct AMX_ *) PACKED; /* 0x0C */
    cell cip PACKED;             /* 0x10 */
    cell frm PACKED;             /* 0x14 */
    cell hea PACKED;             /* 0x18 */
    cell hlw PACKED;             /* 0x1C */
    cell stk PACKED;             /* 0x20 */
    cell stp PACKED;             /* 0x24 */
    s32 flags PACKED;            /* 0x28 */
    cell curline PACKED;         /* 0x2C */
    cell curfile PACKED;         /* 0x30 */
    s32 dbgcode PACKED;          /* 0x34 */
    cell dbgaddr PACKED;         /* 0x38 */
    cell dbgparam PACKED;        /* 0x3C */
    char *dbgname PACKED;        /* 0x40 */
    u8 user[0x30] PACKED;        /* 0x44 */
    s32 error PACKED;            /* 0x74 */
    cell pri PACKED;             /* 0x78 */
    cell alt PACKED;             /* 0x7C */
    cell reset_stk PACKED;       /* 0x80 */
    cell reset_hea PACKED;       /* 0x84 */
    cell sysreq_d PACKED;        /* 0x88 */
} PACKED AMX;

typedef struct {
    s32 size PACKED;
    u16 magic PACKED;
    s8 file_version;
    s8 amx_version;
    s16 flags PACKED;
    s16 defsize PACKED;
    s32 cod PACKED;
    s32 dat PACKED;
} PACKED AMX_HEADER;

enum { AMX_ERR_NONE = 0, AMX_ERR_INVINSTR = 6 };
enum { DBG_INIT, DBG_FILE, DBG_LINE, DBG_SYMBOL, DBG_SRANGE = 8, DBG_SYMTAG = 9 };
#define AMX_FLAG_DEBUG 0x02
#define AMX_FLAG_BROWSE 0x4000
#define AMX_FLAG_RELOC 0x8000

/* Endereco de codigo numa celula de 32 bits: num host de 64 bits exige o codigo abaixo de 4 GB. */
#define PTRCELL(p) ((cell)(__SIZE_TYPE__)(p))
#define DBGPARAM(v) ((v) = *(cell *)(code + cip), cip += sizeof(cell))
#define RELOC_ABS(base, off) (*(cell *)((base) + (off)) += PTRCELL(base))

/* amx_Exec; com index e numparams 0 e amx->flags com BROWSE, devolve a tabela de rotulos em *retval */
extern s32 FUN_00323c80(AMX *amx, cell **retval, s32 index, s32 numparams, ...);

s32 amx_BrowseRelocate(AMX *amx)
{
    AMX_HEADER *hdr;
    u8 *code;
    cell cip;
    s32 codesize;
    s32 op;
    cell *opcode_list;
    s32 debug;
    s32 last_sym_global = 0;

    hdr = (AMX_HEADER *)amx->base;
    code = amx->base + hdr->cod;
    codesize = hdr->dat - hdr->cod;

    amx->dbgcode = DBG_INIT;
    amx->flags = AMX_FLAG_BROWSE;
    debug = amx->debug(amx) == AMX_ERR_NONE;
    if (debug)
        amx->flags |= AMX_FLAG_DEBUG;

    amx->sysreq_d = 0;
    FUN_00323c80(amx, &opcode_list, 0, 0);
    amx->sysreq_d = opcode_list[135];

    cip = 0;
    if (codesize > 0) do {
        op = *(cell *)(code + cip);
        if (op >= 256) {
            amx->flags &= ~AMX_FLAG_BROWSE;
            return AMX_ERR_INVINSTR;
        }
        *(cell *)(code + cip) = opcode_list[op];
        cip += sizeof(cell);
        switch (op) {
        /* instrucoes com um parametro */
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 24: case 26: case 28:
        case 29: case 30: case 31: case 32: case 38: case 39: case 40: case 41:
        case 44: case 45: case 52: case 68: case 69: case 70: case 71: case 87:
        case 88: case 91: case 92: case 105: case 106: case 109: case 110: case 114:
        case 115: case 117: case 118: case 119: case 120: case 121: case 123: case 133:
        case 135:
            cip += sizeof(cell);
            break;
        /* call, jump, os desvios condicionais e switch */
        case 49: case 51: case 53: case 54: case 55: case 56: case 57: case 58:
        case 59: case 60: case 61: case 62: case 63: case 64: case 129:
            RELOC_ABS(code, cip);
            cip += sizeof(cell);
            break;
        case 124: { /* file */
            cell num;
            DBGPARAM(num);
            DBGPARAM(amx->curfile);
            amx->dbgname = (char *)(code + cip);
            cip += num - sizeof(cell);
            if (debug) {
                amx->dbgcode = DBG_FILE;
                amx->debug(amx);
            }
            break;
        }
        case 125: /* line */
            DBGPARAM(amx->curline);
            DBGPARAM(amx->curfile);
            if (debug) {
                amx->dbgcode = DBG_LINE;
                amx->debug(amx);
            }
            break;
        case 126: { /* symbol */
            cell num;
            DBGPARAM(num);
            DBGPARAM(amx->dbgaddr);
            DBGPARAM(amx->dbgparam);
            amx->dbgname = (char *)(code + cip);
            cip += num - 2 * sizeof(cell);
            last_sym_global = (amx->dbgparam >> 8) == 0;
            if (debug && last_sym_global) {
                amx->dbgcode = DBG_SYMBOL;
                amx->debug(amx);
            }
            break;
        }
        case 127: /* srange */
            DBGPARAM(amx->dbgaddr);
            DBGPARAM(amx->dbgparam);
            if (debug && last_sym_global) {
                amx->dbgcode = DBG_SRANGE;
                amx->debug(amx);
            }
            break;
        case 136: /* symtag */
            DBGPARAM(amx->dbgparam);
            if (debug && last_sym_global) {
                amx->dbgcode = DBG_SYMTAG;
                amx->debug(amx);
            }
            break;
        case 130: { /* casetbl */
            cell num;
            s32 i;
            DBGPARAM(num);
            for (i = 0; i <= num; i++)
                RELOC_ABS(code, cip + 2 * i * sizeof(cell));
            cip += (2 * num + 1) * sizeof(cell);
            break;
        }
        /* instrucoes sem parametro */
        case 9: case 23: case 25: case 27: case 33: case 34: case 35: case 36:
        case 37: case 42: case 43: case 46: case 47: case 48: case 50: case 65:
        case 66: case 67: case 72: case 73: case 74: case 75: case 76: case 77:
        case 78: case 79: case 80: case 81: case 82: case 83: case 84: case 85:
        case 86: case 89: case 90: case 93: case 94: case 95: case 96: case 97:
        case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 107:
        case 108: case 111: case 112: case 113: case 116: case 122: case 128: case 131:
        case 132: case 134:
            break;
        default:
            amx->flags &= ~AMX_FLAG_BROWSE;
            return AMX_ERR_INVINSTR;
        }
    } while (cip < codesize);

    amx->flags &= ~AMX_FLAG_BROWSE;
    amx->flags |= AMX_FLAG_RELOC;
    return AMX_ERR_NONE;
}
