/*
 * amx_Exec: interpretador da máquina virtual Small (Pawn), versão GCC com goto calculado.
 * Escrito a partir do asm e do amx.c público da CompuPhase ("This file may be freely used").
 */
#include "../include/function_names.h"
#include "../include/common.h"

#ifdef __mips__
typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 32) /* 4 registradores variáveis (t0-t3) salvos */
#define va_arg(ap, type) (((type *)((ap) += 8))[-8 / (s32)sizeof(type)])
#define va_end(ap) ((void)0)
#else
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap) __builtin_va_end(ap)
#endif

typedef s32 cell;
typedef u32 ucell;
#define PACKED __attribute__((packed))

struct AMX_;
typedef cell (*AMX_NATIVE)(struct AMX_ *amx, cell *params);
typedef s32 (*AMX_CALLBACK)(struct AMX_ *amx, cell index, cell *result, cell *params);
typedef s32 (*AMX_DEBUG)(struct AMX_ *amx);

typedef struct {
    u32 address PACKED;
    char name[20] PACKED;
} PACKED AMX_FUNCSTUB;

typedef struct AMX_ {
    u8 *base PACKED;             /* 0x00 */
    u8 *data PACKED;             /* 0x04 */
    AMX_CALLBACK callback PACKED; /* 0x08 */
    AMX_DEBUG debug PACKED;      /* 0x0C */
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
    u8 user[0x30] PACKED;        /* 0x44: usertags e userdata */
    s32 error PACKED;            /* 0x74 */
    cell pri PACKED;             /* 0x78 */
    cell alt PACKED;             /* 0x7C */
    cell reset_stk PACKED;       /* 0x80 */
    cell reset_hea PACKED;       /* 0x84 */
} PACKED AMX;

typedef struct {
    s32 size PACKED;
    u16 magic PACKED;
    char file_version PACKED;
    char amx_version PACKED;
    s16 flags PACKED;
    s16 defsize PACKED;
    s32 cod PACKED;
    s32 dat PACKED;
    s32 hea PACKED;
    s32 stp PACKED;
    s32 cip PACKED;
    s32 publics PACKED;
    s32 natives PACKED;
} PACKED AMX_HEADER;

enum {
    AMX_ERR_NONE, AMX_ERR_EXIT, AMX_ERR_ASSERT, AMX_ERR_STACKERR, AMX_ERR_BOUNDS, AMX_ERR_MEMACCESS,
    AMX_ERR_INVINSTR, AMX_ERR_STACKLOW, AMX_ERR_HEAPLOW, AMX_ERR_CALLBACK, AMX_ERR_NATIVE, AMX_ERR_DIVIDE,
    AMX_ERR_SLEEP, AMX_ERR_NOTFOUND = 19, AMX_ERR_INDEX = 20, AMX_ERR_INIT = 22
};
enum {
    DBG_INIT, DBG_FILE, DBG_LINE, DBG_SYMBOL, DBG_CLRSYM, DBG_CALL, DBG_RETURN, DBG_TERMINATE, DBG_SRANGE, DBG_SYMTAG
};
#define AMX_FLAG_DEBUG 0x02
#define AMX_FLAG_BROWSE 0x4000
#define AMX_FLAG_RELOC 0x8000
#define AMX_EXEC_MAIN -1
#define AMX_EXEC_CONT -2

extern s32 FUN_00323b28(AMX *amx, void *list, s32 number); /* amx_Register */
extern void *lib_memcpy(void *dst, const void *src, u32 n); /* memcpy */
extern s32 lib_memcmp(const void *a, const void *b, u32 n); /* memcmp */

#ifdef __mips__
/* As duas tabelas de rótulos ficam nos dados do jogo. */
extern void *D_003A9FA0[]; /* amx_opcodelist */
extern void *D_003AA1C8[]; /* amx_opcodelist_nodebug */
#define amx_opcodelist D_003A9FA0
#define amx_opcodelist_nodebug D_003AA1C8
#endif

/* Endereço de código guardado numa célula de 32 bits. Num host de 64 bits só vale com o código abaixo de 4 GB. */
#ifdef __mips__
#define CELLPTR(v) ((void *)(v))
#define PTRCELL(p) ((cell)(p))
#else
#define CELLPTR(v) ((void *)(__UINTPTR_TYPE__)(ucell)(v))
#define PTRCELL(p) ((cell)(__UINTPTR_TYPE__)(p))
#endif
#define JUMPABS(base, ip) ((cell *)CELLPTR(*(ip)))
#define GETPARAM(v) (v = *(cell *)cip++)
#define PUSH(v) (stk -= sizeof(cell), *(cell *)(data + (s32)stk) = v)
#define POP(v) (v = *(cell *)(data + (s32)stk), stk += sizeof(cell))
#define ABORT(amx, v) { (amx)->stk = reset_stk; (amx)->hea = reset_hea; return v; }
#define STKMARGIN ((cell)(16 * sizeof(cell)))
#define CHKMARGIN() if (hea + STKMARGIN > stk) return AMX_ERR_STACKERR
#define CHKSTACK() if (stk > amx->stp) return AMX_ERR_STACKLOW
#define CHKHEAP() if (hea < amx->hlw) return AMX_ERR_HEAPLOW
#define NEXT(cip) goto *CELLPTR(*cip++)

s32 FUN_00323c80(AMX *amx, cell *retval, s32 index, s32 numparams, ...)
{
#ifndef __mips__
static void *amx_opcodelist[] = {
        &&op_none,      &&op_load_pri,  &&op_load_alt,  &&op_load_s_pri,
        &&op_load_s_alt,&&op_lref_pri,  &&op_lref_alt,  &&op_lref_s_pri,
        &&op_lref_s_alt,&&op_load_i,    &&op_lodb_i,    &&op_const_pri,
        &&op_const_alt, &&op_addr_pri,  &&op_addr_alt,  &&op_stor_pri,
        &&op_stor_alt,  &&op_stor_s_pri,&&op_stor_s_alt,&&op_sref_pri,
        &&op_sref_alt,  &&op_sref_s_pri,&&op_sref_s_alt,&&op_stor_i,
        &&op_strb_i,    &&op_lidx,      &&op_lidx_b,    &&op_idxaddr,
        &&op_idxaddr_b, &&op_align_pri, &&op_align_alt, &&op_lctrl,
        &&op_sctrl,     &&op_move_pri,  &&op_move_alt,  &&op_xchg,
        &&op_push_pri,  &&op_push_alt,  &&op_push_r,    &&op_push_c,
        &&op_push,      &&op_push_s,    &&op_pop_pri,   &&op_pop_alt,
        &&op_stack,     &&op_heap,      &&op_proc,      &&op_ret,
        &&op_retn,      &&op_call,      &&op_call_pri,  &&op_jump,
        &&op_jrel,      &&op_jzer,      &&op_jnz,       &&op_jeq,
        &&op_jneq,      &&op_jless,     &&op_jleq,      &&op_jgrtr,
        &&op_jgeq,      &&op_jsless,    &&op_jsleq,     &&op_jsgrtr,
        &&op_jsgeq,     &&op_shl,       &&op_shr,       &&op_sshr,
        &&op_shl_c_pri, &&op_shl_c_alt, &&op_shr_c_pri, &&op_shr_c_alt,
        &&op_smul,      &&op_sdiv,      &&op_sdiv_alt,  &&op_umul,
        &&op_udiv,      &&op_udiv_alt,  &&op_add,       &&op_sub,
        &&op_sub_alt,   &&op_and,       &&op_or,        &&op_xor,
        &&op_not,       &&op_neg,       &&op_invert,    &&op_add_c,
        &&op_smul_c,    &&op_zero_pri,  &&op_zero_alt,  &&op_zero,
        &&op_zero_s,    &&op_sign_pri,  &&op_sign_alt,  &&op_eq,
        &&op_neq,       &&op_less,      &&op_leq,       &&op_grtr,
        &&op_geq,       &&op_sless,     &&op_sleq,      &&op_sgrtr,
        &&op_sgeq,      &&op_eq_c_pri,  &&op_eq_c_alt,  &&op_inc_pri,
        &&op_inc_alt,   &&op_inc,       &&op_inc_s,     &&op_inc_i,
        &&op_dec_pri,   &&op_dec_alt,   &&op_dec,       &&op_dec_s,
        &&op_dec_i,     &&op_movs,      &&op_cmps,      &&op_fill,
        &&op_halt,      &&op_bounds,    &&op_sysreq_pri,&&op_sysreq_c,
        &&op_file,      &&op_line,      &&op_symbol,    &&op_srange,
        &&op_jump_pri,  &&op_switch,    &&op_casetbl,   &&op_swap_pri,
        &&op_swap_alt,  &&op_pushaddr,  &&op_nop,       &&op_sysreq_d,
        &&op_symtag };
static void *amx_opcodelist_nodebug[] = {
        &&op_none,      &&op_load_pri,  &&op_load_alt,  &&op_load_s_pri,
        &&op_load_s_alt,&&op_lref_pri,  &&op_lref_alt,  &&op_lref_s_pri,
        &&op_lref_s_alt,&&op_load_i,    &&op_lodb_i,    &&op_const_pri,
        &&op_const_alt, &&op_addr_pri,  &&op_addr_alt,  &&op_stor_pri,
        &&op_stor_alt,  &&op_stor_s_pri,&&op_stor_s_alt,&&op_sref_pri,
        &&op_sref_alt,  &&op_sref_s_pri,&&op_sref_s_alt,&&op_stor_i,
        &&op_strb_i,    &&op_lidx,      &&op_lidx_b,    &&op_idxaddr,
        &&op_idxaddr_b, &&op_align_pri, &&op_align_alt, &&op_lctrl,
        &&op_sctrl,     &&op_move_pri,  &&op_move_alt,  &&op_xchg,
        &&op_push_pri,  &&op_push_alt,  &&op_push_r,    &&op_push_c,
        &&op_push,      &&op_push_s,    &&op_pop_pri,   &&op_pop_alt,
        &&op_stack_nodebug, &&op_heap,         &&op_proc,      &&op_ret_nodebug,
        &&op_retn_nodebug,  &&op_call_nodebug, &&op_call_pri_nodebug, &&op_jump,
        &&op_jrel,      &&op_jzer,      &&op_jnz,       &&op_jeq,
        &&op_jneq,      &&op_jless,     &&op_jleq,      &&op_jgrtr,
        &&op_jgeq,      &&op_jsless,    &&op_jsleq,     &&op_jsgrtr,
        &&op_jsgeq,     &&op_shl,       &&op_shr,       &&op_sshr,
        &&op_shl_c_pri, &&op_shl_c_alt, &&op_shr_c_pri, &&op_shr_c_alt,
        &&op_smul,      &&op_sdiv,      &&op_sdiv_alt,  &&op_umul,
        &&op_udiv,      &&op_udiv_alt,  &&op_add,       &&op_sub,
        &&op_sub_alt,   &&op_and,       &&op_or,        &&op_xor,
        &&op_not,       &&op_neg,       &&op_invert,    &&op_add_c,
        &&op_smul_c,    &&op_zero_pri,  &&op_zero_alt,  &&op_zero,
        &&op_zero_s,    &&op_sign_pri,  &&op_sign_alt,  &&op_eq,
        &&op_neq,       &&op_less,      &&op_leq,       &&op_grtr,
        &&op_geq,       &&op_sless,     &&op_sleq,      &&op_sgrtr,
        &&op_sgeq,      &&op_eq_c_pri,  &&op_eq_c_alt,  &&op_inc_pri,
        &&op_inc_alt,   &&op_inc,       &&op_inc_s,     &&op_inc_i,
        &&op_dec_pri,   &&op_dec_alt,   &&op_dec,       &&op_dec_s,
        &&op_dec_i,     &&op_movs,      &&op_cmps,      &&op_fill,
        &&op_halt,      &&op_bounds,    &&op_sysreq_pri,&&op_sysreq_c,
        &&op_file,      &&op_line_nodebug, &&op_symbol_nodebug, &&op_srange_nodebug,
        &&op_jump_pri,  &&op_switch,    &&op_casetbl,   &&op_swap_pri,
        &&op_swap_alt,  &&op_pushaddr,  &&op_nop,       &&op_sysreq_d,
        &&op_symtag_nodebug };
#endif
  AMX_HEADER *hdr;
  AMX_FUNCSTUB *func;
  u8 *code, *data;
  cell pri,alt,stk,frm,hea;
  cell reset_stk, reset_hea, *cip;
  cell offs;
  ucell codesize;
  s32 num,i;
  va_list ap;
  s32 debug;

  /* HACK: return label table (for amx_BrowseRelocate) if amx structure
   * has the AMX_FLAG_BROWSE flag set.
   */
  if ((amx->flags & AMX_FLAG_BROWSE)==AMX_FLAG_BROWSE) {
#ifdef __mips__
  /* sem código: só mantém vivos os rótulos que as tabelas do jogo usam (0 bytes) */
  __asm__("" : : "i"(&&op_none), "i"(&&op_load_pri), "i"(&&op_load_alt), "i"(&&op_load_s_pri), "i"(&&op_load_s_alt), "i"(&&op_lref_pri), "i"(&&op_lref_alt), "i"(&&op_lref_s_pri), "i"(&&op_lref_s_alt), "i"(&&op_load_i));
  __asm__("" : : "i"(&&op_lodb_i), "i"(&&op_const_pri), "i"(&&op_const_alt), "i"(&&op_addr_pri), "i"(&&op_addr_alt), "i"(&&op_stor_pri), "i"(&&op_stor_alt), "i"(&&op_stor_s_pri), "i"(&&op_stor_s_alt), "i"(&&op_sref_pri));
  __asm__("" : : "i"(&&op_sref_alt), "i"(&&op_sref_s_pri), "i"(&&op_sref_s_alt), "i"(&&op_stor_i), "i"(&&op_strb_i), "i"(&&op_lidx), "i"(&&op_lidx_b), "i"(&&op_idxaddr), "i"(&&op_idxaddr_b), "i"(&&op_align_pri));
  __asm__("" : : "i"(&&op_align_alt), "i"(&&op_lctrl), "i"(&&op_sctrl), "i"(&&op_move_pri), "i"(&&op_move_alt), "i"(&&op_xchg), "i"(&&op_push_pri), "i"(&&op_push_alt), "i"(&&op_push_r), "i"(&&op_push_c));
  __asm__("" : : "i"(&&op_push), "i"(&&op_push_s), "i"(&&op_pop_pri), "i"(&&op_pop_alt), "i"(&&op_stack), "i"(&&op_heap), "i"(&&op_proc), "i"(&&op_ret), "i"(&&op_retn), "i"(&&op_call));
  __asm__("" : : "i"(&&op_call_pri), "i"(&&op_jump), "i"(&&op_jrel), "i"(&&op_jzer), "i"(&&op_jnz), "i"(&&op_jeq), "i"(&&op_jneq), "i"(&&op_jless), "i"(&&op_jleq), "i"(&&op_jgrtr));
  __asm__("" : : "i"(&&op_jgeq), "i"(&&op_jsless), "i"(&&op_jsleq), "i"(&&op_jsgrtr), "i"(&&op_jsgeq), "i"(&&op_shl), "i"(&&op_shr), "i"(&&op_sshr), "i"(&&op_shl_c_pri), "i"(&&op_shl_c_alt));
  __asm__("" : : "i"(&&op_shr_c_pri), "i"(&&op_shr_c_alt), "i"(&&op_smul), "i"(&&op_sdiv), "i"(&&op_sdiv_alt), "i"(&&op_umul), "i"(&&op_udiv), "i"(&&op_udiv_alt), "i"(&&op_add), "i"(&&op_sub));
  __asm__("" : : "i"(&&op_sub_alt), "i"(&&op_and), "i"(&&op_or), "i"(&&op_xor), "i"(&&op_not), "i"(&&op_neg), "i"(&&op_invert), "i"(&&op_add_c), "i"(&&op_smul_c), "i"(&&op_zero_pri));
  __asm__("" : : "i"(&&op_zero_alt), "i"(&&op_zero), "i"(&&op_zero_s), "i"(&&op_sign_pri), "i"(&&op_sign_alt), "i"(&&op_eq), "i"(&&op_neq), "i"(&&op_less), "i"(&&op_leq), "i"(&&op_grtr));
  __asm__("" : : "i"(&&op_geq), "i"(&&op_sless), "i"(&&op_sleq), "i"(&&op_sgrtr), "i"(&&op_sgeq), "i"(&&op_eq_c_pri), "i"(&&op_eq_c_alt), "i"(&&op_inc_pri), "i"(&&op_inc_alt), "i"(&&op_inc));
  __asm__("" : : "i"(&&op_inc_s), "i"(&&op_inc_i), "i"(&&op_dec_pri), "i"(&&op_dec_alt), "i"(&&op_dec), "i"(&&op_dec_s), "i"(&&op_dec_i), "i"(&&op_movs), "i"(&&op_cmps), "i"(&&op_fill));
  __asm__("" : : "i"(&&op_halt), "i"(&&op_bounds), "i"(&&op_sysreq_pri), "i"(&&op_sysreq_c), "i"(&&op_file), "i"(&&op_line), "i"(&&op_symbol), "i"(&&op_srange), "i"(&&op_jump_pri), "i"(&&op_switch));
  __asm__("" : : "i"(&&op_casetbl), "i"(&&op_swap_pri), "i"(&&op_swap_alt), "i"(&&op_pushaddr), "i"(&&op_nop), "i"(&&op_sysreq_d), "i"(&&op_symtag), "i"(&&op_stack_nodebug), "i"(&&op_ret_nodebug), "i"(&&op_retn_nodebug));
  __asm__("" : : "i"(&&op_call_nodebug), "i"(&&op_call_pri_nodebug), "i"(&&op_line_nodebug), "i"(&&op_symbol_nodebug), "i"(&&op_srange_nodebug), "i"(&&op_symtag_nodebug));
#endif

    *retval=PTRCELL((amx->flags & AMX_FLAG_DEBUG)==0 ? amx_opcodelist_nodebug : amx_opcodelist);
    return 0;
  } /* if */

  if (amx->callback==0)
    return AMX_ERR_CALLBACK;
  i=FUN_00323b28(amx,0,0);   /* verify that all natives are registered */
  if (i!=AMX_ERR_NONE)
    return i;

  if ((amx->flags & AMX_FLAG_RELOC)==0)
    return AMX_ERR_INIT;
  debug= (amx->flags & AMX_FLAG_DEBUG)!=0;

  /* set up the registers */
  hdr=(AMX_HEADER *)amx->base;
  codesize=(ucell)(hdr->dat-hdr->cod);
  code=amx->base+(s32)hdr->cod;
  data=(amx->data!=0) ? amx->data : amx->base+(s32)hdr->dat;
  hea=amx->hea;
  stk=amx->stk;
  reset_stk=stk;
  reset_hea=hea;
  frm=0;        /* just to avoid compiler warnings */

  /* get the start address */
  if (index==AMX_EXEC_MAIN) {
    if (hdr->cip<0)
      return AMX_ERR_INDEX;
    cip=(cell *)(code + (s32)hdr->cip);
  } else if (index==AMX_EXEC_CONT) {
    /* all registers: pri, alt, frm, cip, hea, stk, reset_stk, reset_hea */
    frm=amx->frm;
    stk=amx->stk;
    hea=amx->hea;
    pri=amx->pri;
    alt=amx->alt;
    reset_stk=amx->reset_stk;
    reset_hea=amx->reset_hea;
    cip=(cell *)(code + (s32)amx->cip);
  } else if (index<0) {
    return AMX_ERR_INDEX;
  } else {
    if ((ucell)index>=(ucell)((hdr->natives-hdr->publics)/hdr->defsize))
      return AMX_ERR_INDEX;
    func=(AMX_FUNCSTUB *)(amx->base + (s32)hdr->publics + index*hdr->defsize);
    cip=(cell *)(code + (s32)func->address);
  } /* if */
  /* check values just copied */
  CHKSTACK();
  CHKHEAP();

  if (debug && index!=AMX_EXEC_CONT) {
    /* set the entry point in the debugger by marking a "call" to the
     * exported function
     */
    amx->dbgcode=DBG_CALL;
    amx->dbgaddr=(ucell)((u8*)cip-code);
    amx->debug(amx);
  } /* if */

  /* sanity checks */

  if (index!=AMX_EXEC_CONT) {
    /* push the parameters to the stack (in reverse order) */
    if (numparams<0) {
      cell *params;
      numparams=-numparams;
      stk-=numparams*sizeof(cell);
      va_start(ap,numparams);
      params = va_arg(ap,cell*);
      va_end(ap);
      for (i=0; i<numparams; i++)
        *(cell *)(data+(s32)stk+i*sizeof(cell))=params[i];
    } else {
      stk-=numparams*sizeof(cell);
      va_start(ap,numparams);
      for (i=0; i<numparams; i++)
        *(cell *)(data+(s32)stk+i*sizeof(cell))=va_arg(ap,cell);
      va_end(ap);
    } /* if */
    PUSH(numparams*sizeof(cell));
    PUSH(0);                    /* zero return address */
  } /* if */
  /* check stack/heap before starting to run */
  CHKMARGIN();

  /* start running */
  NEXT(cip);

  op_none:
    ABORT(amx,AMX_ERR_INVINSTR);
  op_load_pri:
    GETPARAM(offs);
    pri= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_load_alt:
    GETPARAM(offs);
    alt= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_load_s_pri:
    GETPARAM(offs);
    pri= * (cell *)(data+(s32)frm+(s32)offs);
    NEXT(cip);
  op_load_s_alt:
    GETPARAM(offs);
    alt= * (cell *)(data+(s32)frm+(s32)offs);
    NEXT(cip);
  op_lref_pri:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)offs);
    pri= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_lref_alt:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)offs);
    alt= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_lref_s_pri:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)frm+(s32)offs);
    pri= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_lref_s_alt:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)frm+(s32)offs);
    alt= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_load_i:
    /* verify address */
    if (pri>=hea && pri<stk || (ucell)pri>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    pri= * (cell *)(data+(s32)pri);
    NEXT(cip);
  op_lodb_i:
    GETPARAM(offs);
    /* verify address */
    if (pri>=hea && pri<stk || (ucell)pri>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    switch (offs) {
    case 1:
      pri= * (data+(s32)pri);
      break;
    case 2:
      pri= * (u16 *)(data+(s32)pri);
      break;
    case 4:
      pri= * (u32 *)(data+(s32)pri);
      break;
    } /* switch */
    NEXT(cip);
  op_const_pri:
    GETPARAM(pri);
    NEXT(cip);
  op_const_alt:
    GETPARAM(alt);
    NEXT(cip);
  op_addr_pri:
    GETPARAM(pri);
    pri+=frm;
    NEXT(cip);
  op_addr_alt:
    GETPARAM(alt);
    alt+=frm;
    NEXT(cip);
  op_stor_pri:
    GETPARAM(offs);
    *(cell *)(data+(s32)offs)=pri;
    NEXT(cip);
  op_stor_alt:
    GETPARAM(offs);
    *(cell *)(data+(s32)offs)=alt;
    NEXT(cip);
  op_stor_s_pri:
    GETPARAM(offs);
    *(cell *)(data+(s32)frm+(s32)offs)=pri;
    NEXT(cip);
  op_stor_s_alt:
    GETPARAM(offs);
    *(cell *)(data+(s32)frm+(s32)offs)=alt;
    NEXT(cip);
  op_sref_pri:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)offs);
    *(cell *)(data+(s32)offs)=pri;
    NEXT(cip);
  op_sref_alt:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)offs);
    *(cell *)(data+(s32)offs)=alt;
    NEXT(cip);
  op_sref_s_pri:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)frm+(s32)offs);
    *(cell *)(data+(s32)offs)=pri;
    NEXT(cip);
  op_sref_s_alt:
    GETPARAM(offs);
    offs= * (cell *)(data+(s32)frm+(s32)offs);
    *(cell *)(data+(s32)offs)=alt;
    NEXT(cip);
  op_stor_i:
    /* verify address */
    if (alt>=hea && alt<stk || (ucell)alt>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    *(cell *)(data+(s32)alt)=pri;
    NEXT(cip);
  op_strb_i:
    GETPARAM(offs);
    /* verify address */
    if (alt>=hea && alt<stk || (ucell)alt>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    switch (offs) {
    case 1:
      *(data+(s32)alt)=(u8)pri;
      break;
    case 2:
      *(u16 *)(data+(s32)alt)=(u16)pri;
      break;
    case 4:
      *(u32 *)(data+(s32)alt)=(u32)pri;
      break;
    } /* switch */
    NEXT(cip);
  op_lidx:
    offs=pri*sizeof(cell)+alt;
    /* verify address */
    if (offs>=hea && offs<stk || (ucell)offs>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    pri= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_lidx_b:
    GETPARAM(offs);
    offs=(pri << (s32)offs)+alt;
    /* verify address */
    if (offs>=hea && offs<stk || (ucell)offs>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    pri= * (cell *)(data+(s32)offs);
    NEXT(cip);
  op_idxaddr:
    pri=pri*sizeof(cell)+alt;
    NEXT(cip);
  op_idxaddr_b:
    GETPARAM(offs);
    pri=(pri << (s32)offs)+alt;
    NEXT(cip);
  op_align_pri:
    GETPARAM(offs);
    if ((ucell)offs<sizeof(cell))
      pri ^= sizeof(cell)-offs;
    NEXT(cip);
  op_align_alt:
    GETPARAM(offs);
    if ((ucell)offs<sizeof(cell))
      alt ^= sizeof(cell)-offs;
    NEXT(cip);
  op_lctrl:
    GETPARAM(offs);
    switch (offs) {
    case 0:
      pri=hdr->cod;
      break;
    case 1:
      pri=hdr->dat;
      break;
    case 2:
      pri=hea;
      break;
    case 3:
      pri=amx->stp;
      break;
    case 4:
      pri=stk;
      break;
    case 5:
      pri=frm;
      break;
    case 6:
      pri=(cell)((u8 *)cip - code);
      break;
    } /* switch */
    NEXT(cip);
  op_sctrl:
    GETPARAM(offs);
    switch (offs) {
    case 0:
    case 1:
    case 3:
      /* cannot change these parameters */
      break;
    case 2:
      hea=pri;
      break;
    case 4:
      stk=pri;
      break;
    case 5:
      frm=pri;
      break;
    case 6:
      cip=(cell *)(code + (s32)pri);
      break;
    } /* switch */
    NEXT(cip);
  op_move_pri:
    pri=alt;
    NEXT(cip);
  op_move_alt:
    alt=pri;
    NEXT(cip);
  op_xchg:
    offs=pri;         /* offs is a temporary variable */
    pri=alt;
    alt=offs;
    NEXT(cip);
  op_push_pri:
    PUSH(pri);
    NEXT(cip);
  op_push_alt:
    PUSH(alt);
    NEXT(cip);
  op_push_c:
    GETPARAM(offs);
    PUSH(offs);
    NEXT(cip);
  op_push_r:
    GETPARAM(offs);
    while (offs--)
      PUSH(pri);
    NEXT(cip);
  op_push:
    GETPARAM(offs);
    PUSH(* (cell *)(data+(s32)offs));
    NEXT(cip);
  op_push_s:
    GETPARAM(offs);
    PUSH(* (cell *)(data+(s32)frm+(s32)offs));
    NEXT(cip);
  op_pop_pri:
    POP(pri);
    NEXT(cip);
  op_pop_alt:
    POP(alt);
    NEXT(cip);
  op_stack:
    GETPARAM(offs);
    alt=stk;
    stk+=offs;
    CHKMARGIN();
    CHKSTACK();
    if (debug && offs>0) {
      amx->dbgcode=DBG_CLRSYM;
      amx->stk=stk;
      amx->hea=hea;
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_stack_nodebug:
    GETPARAM(offs);
    alt=stk;
    stk+=offs;
    CHKMARGIN();
    CHKSTACK();
    NEXT(cip);
  op_heap:
    GETPARAM(offs);
    alt=hea;
    hea+=offs;
    CHKMARGIN();
    CHKHEAP();
    NEXT(cip);
  op_proc:
    PUSH(frm);
    frm=stk;
    CHKMARGIN();
    NEXT(cip);
  op_ret:
    POP(frm);
    POP(offs);
    /* verify the return address */
    if ((ucell)offs>=codesize)
      ABORT(amx,AMX_ERR_MEMACCESS);
    cip=(cell *)(code+(s32)offs);
    if (debug) {
      amx->stk=stk;
      amx->hea=hea;
      amx->dbgcode=DBG_RETURN;
      amx->dbgparam=pri;    /* store "return value" */
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_ret_nodebug:
    POP(frm);
    POP(offs);
    /* verify the return address */
    if ((ucell)offs>=codesize)
      ABORT(amx,AMX_ERR_MEMACCESS);
    cip=(cell *)(code+(s32)offs);
    NEXT(cip);
  op_retn:
    POP(frm);
    POP(offs);
    /* verify the return address */
    if ((ucell)offs>=codesize)
      ABORT(amx,AMX_ERR_MEMACCESS);
    cip=(cell *)(code+(s32)offs);
    stk+= *(cell *)(data+(s32)stk) + sizeof(cell); /* remove parameters from the stack */
    if (debug) {
      amx->stk=stk;
      amx->hea=hea;
      amx->dbgcode=DBG_RETURN;
      amx->dbgparam=pri;    /* store "return value" */
      amx->debug(amx);
      amx->dbgcode=DBG_CLRSYM;
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_retn_nodebug:
    POP(frm);
    POP(offs);
    /* verify the return address */
    if ((ucell)offs>=codesize)
      ABORT(amx,AMX_ERR_MEMACCESS);
    cip=(cell *)(code+(s32)offs);
    stk+= *(cell *)(data+(s32)stk) + sizeof(cell); /* remove parameters from the stack */
    NEXT(cip);
  op_call:
    PUSH(((u8 *)cip-code)+sizeof(cell));    /* push address behind instruction */
    cip=JUMPABS(code, cip);                     /* jump to the address */
    if (debug) {
      amx->dbgcode=DBG_CALL;
      amx->dbgaddr=(ucell)((u8*)cip-code);
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_call_nodebug:
    PUSH(((u8 *)cip-code)+sizeof(cell));    /* push address behind instruction */
    cip=JUMPABS(code, cip);                     /* jump to the address */
    NEXT(cip);
  op_call_pri:
    PUSH((u8 *)cip-code);
    cip=(cell *)(code+(s32)pri);
    if (debug) {
      amx->dbgcode=DBG_CALL;
      amx->dbgaddr=pri;
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_call_pri_nodebug:
    PUSH((u8 *)cip-code);
    cip=(cell *)(code+(s32)pri);
    NEXT(cip);
  op_jump:
    /* since the GETPARAM() macro modifies cip, you cannot
     * do GETPARAM(cip) directly */
    cip=JUMPABS(code, cip);
    NEXT(cip);
  op_jrel:
    offs=*cip;
    cip=(cell *)((u8 *)cip + (s32)offs + sizeof(cell));
    NEXT(cip);
  op_jzer:
    if (pri==0)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jnz:
    if (pri!=0)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jeq:
    if (pri==alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jneq:
    if (pri!=alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jless:
    if ((ucell)pri < (ucell)alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jleq:
    if ((ucell)pri <= (ucell)alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jgrtr:
    if ((ucell)pri > (ucell)alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jgeq:
    if ((ucell)pri >= (ucell)alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jsless:
    if (pri<alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jsleq:
    if (pri<=alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jsgrtr:
    if (pri>alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_jsgeq:
    if (pri>=alt)
      cip=JUMPABS(code, cip);
    else
      cip=(cell *)((u8 *)cip+sizeof(cell));
    NEXT(cip);
  op_shl:
    pri<<=alt;
    NEXT(cip);
  op_shr:
    pri=(ucell)pri >> (ucell)alt;
    NEXT(cip);
  op_sshr:
    pri>>=alt;
    NEXT(cip);
  op_shl_c_pri:
    GETPARAM(offs);
    pri<<=offs;
    NEXT(cip);
  op_shl_c_alt:
    GETPARAM(offs);
    alt<<=offs;
    NEXT(cip);
  op_shr_c_pri:
    GETPARAM(offs);
    pri=(ucell)pri >> (ucell)offs;
    NEXT(cip);
  op_shr_c_alt:
    GETPARAM(offs);
    alt=(ucell)alt >> (ucell)offs;
    NEXT(cip);
  op_smul:
    pri*=alt;
    NEXT(cip);
  op_sdiv:
    if (alt==0)
      ABORT(amx,AMX_ERR_DIVIDE);
    /* divide must always round down; this is a bit
     * involved to do in a machine-independent way.
     */
    offs=(pri % alt + alt) % alt;     /* true modulus */
    pri=(pri - offs) / alt;           /* division result */
    alt=offs;
    NEXT(cip);
  op_sdiv_alt:
    if (pri==0)
      ABORT(amx,AMX_ERR_DIVIDE);
    /* divide must always round down; this is a bit
     * involved to do in a machine-independent way.
     */
    offs=(alt % pri + pri) % pri;     /* true modulus */
    pri=(alt - offs) / pri;           /* division result */
    alt=offs;
    NEXT(cip);
  op_umul:
    pri=(ucell)pri * (ucell)alt;
    NEXT(cip);
  op_udiv:
    if (alt==0)
      ABORT(amx,AMX_ERR_DIVIDE);
    offs=(ucell)pri % (ucell)alt;     /* temporary storage */
    pri=(ucell)pri / (ucell)alt;
    alt=offs;
    NEXT(cip);
  op_udiv_alt:
    if (pri==0)
      ABORT(amx,AMX_ERR_DIVIDE);
    offs=(ucell)alt % (ucell)pri;     /* temporary storage */
    pri=(ucell)alt / (ucell)pri;
    alt=offs;
    NEXT(cip);
  op_add:
    pri+=alt;
    NEXT(cip);
  op_sub:
    pri-=alt;
    NEXT(cip);
  op_sub_alt:
    pri=alt-pri;
    NEXT(cip);
  op_and:
    pri&=alt;
    NEXT(cip);
  op_or:
    pri|=alt;
    NEXT(cip);
  op_xor:
    pri^=alt;
    NEXT(cip);
  op_not:
    pri=!pri;
    NEXT(cip);
  op_neg:
    pri=-pri;
    NEXT(cip);
  op_invert:
    pri=~pri;
    NEXT(cip);
  op_add_c:
    GETPARAM(offs);
    pri+=offs;
    NEXT(cip);
  op_smul_c:
    GETPARAM(offs);
    pri*=offs;
    NEXT(cip);
  op_zero_pri:
    pri=0;
    NEXT(cip);
  op_zero_alt:
    alt=0;
    NEXT(cip);
  op_zero:
    GETPARAM(offs);
    *(cell *)(data+(s32)offs)=0;
    NEXT(cip);
  op_zero_s:
    GETPARAM(offs);
    *(cell *)(data+(s32)frm+(s32)offs)=0;
    NEXT(cip);
  op_sign_pri:
    if ((pri & 0xff)>=0x80)
      pri|= ~ (ucell)0xff;
    NEXT(cip);
  op_sign_alt:
    if ((alt & 0xff)>=0x80)
      alt|= ~ (ucell)0xff;
    NEXT(cip);
  op_eq:
    pri= pri==alt ? 1 : 0;
    NEXT(cip);
  op_neq:
    pri= pri!=alt ? 1 : 0;
    NEXT(cip);
  op_less:
    pri= (ucell)pri < (ucell)alt ? 1 : 0;
    NEXT(cip);
  op_leq:
    pri= (ucell)pri <= (ucell)alt ? 1 : 0;
    NEXT(cip);
  op_grtr:
    pri= (ucell)pri > (ucell)alt ? 1 : 0;
    NEXT(cip);
  op_geq:
    pri= (ucell)pri >= (ucell)alt ? 1 : 0;
    NEXT(cip);
  op_sless:
    pri= pri<alt ? 1 : 0;
    NEXT(cip);
  op_sleq:
    pri= pri<=alt ? 1 : 0;
    NEXT(cip);
  op_sgrtr:
    pri= pri>alt ? 1 : 0;
    NEXT(cip);
  op_sgeq:
    pri= pri>=alt ? 1 : 0;
    NEXT(cip);
  op_eq_c_pri:
    GETPARAM(offs);
    pri= pri==offs ? 1 : 0;
    NEXT(cip);
  op_eq_c_alt:
    GETPARAM(offs);
    pri= alt==offs ? 1 : 0;
    NEXT(cip);
  op_inc_pri:
    pri++;
    NEXT(cip);
  op_inc_alt:
    alt++;
    NEXT(cip);
  op_inc:
    GETPARAM(offs);
    *(cell *)(data+(s32)offs) += 1;
    NEXT(cip);
  op_inc_s:
    GETPARAM(offs);
    *(cell *)(data+(s32)frm+(s32)offs) += 1;
    NEXT(cip);
  op_inc_i:
    *(cell *)(data+(s32)pri) += 1;
    NEXT(cip);
  op_dec_pri:
    pri--;
    NEXT(cip);
  op_dec_alt:
    alt--;
    NEXT(cip);
  op_dec:
    GETPARAM(offs);
    *(cell *)(data+(s32)offs) -= 1;
    NEXT(cip);
  op_dec_s:
    GETPARAM(offs);
    *(cell *)(data+(s32)frm+(s32)offs) -= 1;
    NEXT(cip);
  op_dec_i:
    *(cell *)(data+(s32)pri) -= 1;
    NEXT(cip);
  op_movs:
    GETPARAM(offs);
    /* verify top & bottom memory addresses, for both source and destination
     * addresses
     */
    if (pri>=hea && pri<stk || (ucell)pri>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if ((pri+offs)>hea && (pri+offs)<stk || (ucell)(pri+offs)>(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if (alt>=hea && alt<stk || (ucell)alt>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if ((alt+offs)>hea && (alt+offs)<stk || (ucell)(alt+offs)>(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    lib_memcpy(data+(s32)alt, data+(s32)pri, (s32)offs);
    NEXT(cip);
  op_cmps:
    GETPARAM(offs);
    /* verify top & bottom memory addresses, for both source and destination
     * addresses
     */
    if (pri>=hea && pri<stk || (ucell)pri>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if ((pri+offs)>hea && (pri+offs)<stk || (ucell)(pri+offs)>(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if (alt>=hea && alt<stk || (ucell)alt>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if ((alt+offs)>hea && (alt+offs)<stk || (ucell)(alt+offs)>(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    pri=lib_memcmp(data+(s32)alt, data+(s32)pri, (s32)offs);
    NEXT(cip);
  op_fill:
    GETPARAM(offs);
    /* verify top & bottom memory addresses */
    if (alt>=hea && alt<stk || (ucell)alt>=(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    if ((alt+offs)>hea && (alt+offs)<stk || (ucell)(alt+offs)>(ucell)amx->stp)
      ABORT(amx,AMX_ERR_MEMACCESS);
    for (i=(s32)alt; offs>=sizeof(cell); i+=sizeof(cell), offs-=sizeof(cell))
      *(cell *)(data+i) = pri;
    NEXT(cip);
  op_halt:
    GETPARAM(offs);
    if (retval!=0)
      *retval=pri;
    /* store complete status */
    amx->frm=frm;
    amx->stk=stk;
    amx->hea=hea;
    amx->pri=pri;
    amx->alt=alt;
    amx->cip=(cell)((u8*)cip-code);
    if (debug) {
      amx->dbgcode=DBG_TERMINATE;
      amx->dbgaddr=(cell)((u8 *)cip-code);
      amx->dbgparam=offs;
      amx->debug(amx);
    } /* if */
    if (offs==AMX_ERR_SLEEP) {
      amx->reset_stk=reset_stk;
      amx->reset_hea=reset_hea;
      return (s32)offs;
    } /* if */
    ABORT(amx,(s32)offs);
  op_bounds:
    GETPARAM(offs);
    if ((ucell)pri>(ucell)offs)
      ABORT(amx,AMX_ERR_BOUNDS);
    NEXT(cip);
  op_sysreq_pri:
    /* save a few registers */
    amx->cip=(cell)((u8 *)cip-code);
    amx->hea=hea;
    amx->frm=frm;
    amx->stk=stk;
    num=amx->callback(amx,pri,&pri,(cell *)(data+(s32)stk));
    if (num!=AMX_ERR_NONE) {
      if (num==AMX_ERR_SLEEP) {
        amx->pri=pri;
        amx->alt=alt;
        amx->reset_stk=reset_stk;
        amx->reset_hea=reset_hea;
        return num;
      } /* if */
      ABORT(amx,num);
    } /* if */
    NEXT(cip);
  op_sysreq_c:
    GETPARAM(offs);
    /* save a few registers */
    amx->cip=(cell)((u8 *)cip-code);
    amx->hea=hea;
    amx->frm=frm;
    amx->stk=stk;
    num=amx->callback(amx,offs,&pri,(cell *)(data+(s32)stk));
    if (num!=AMX_ERR_NONE) {
      if (num==AMX_ERR_SLEEP) {
        amx->pri=pri;
        amx->alt=alt;
        amx->reset_stk=reset_stk;
        amx->reset_hea=reset_hea;
        return num;
      } /* if */
      ABORT(amx,num);
    } /* if */
    NEXT(cip);
  op_sysreq_d:
    GETPARAM(offs);
    /* save a few registers */
    amx->cip=(cell)((u8 *)cip-code);
    amx->hea=hea;
    amx->frm=frm;
    amx->stk=stk;
    pri=((AMX_NATIVE)CELLPTR(offs))(amx,(cell *)(data+(s32)stk));
    if (amx->error!=AMX_ERR_NONE) {
      if (amx->error==AMX_ERR_SLEEP) {
        amx->pri=pri;
        amx->alt=alt;
        amx->reset_stk=reset_stk;
        amx->reset_hea=reset_hea;
        return num;
      } /* if */
      ABORT(amx,amx->error);
    } /* if */
    NEXT(cip);
  op_file:
    GETPARAM(offs);
    cip=(cell *)((u8 *)cip + (s32)offs);
    NEXT(cip);
  op_line:
    GETPARAM(amx->curline);
    GETPARAM(amx->curfile);
    if (debug) {
      amx->frm=frm;
      amx->stk=stk;
      amx->hea=hea;
      amx->dbgcode=DBG_LINE;
      num=amx->debug(amx);
      if (num!=AMX_ERR_NONE)
{
        if (num==AMX_ERR_SLEEP) {
          amx->pri=pri;
          amx->alt=alt;
          amx->cip=(cell)((u8 *)cip-code);
          amx->reset_stk=reset_stk;
          amx->reset_hea=reset_hea;
          /* sem return: no original também cai no ABORT (1d98) */
        }
        ABORT(amx,num);
      }
    } /* if */
    NEXT(cip);
  op_line_nodebug:
    GETPARAM(amx->curline);
    GETPARAM(amx->curfile);
    NEXT(cip);
  op_symbol:
    GETPARAM(offs);
    GETPARAM(amx->dbgaddr);
    GETPARAM(amx->dbgparam);
    amx->dbgname=(char *)cip;
    cip=(cell *)((u8 *)cip + (s32)offs - 2*sizeof(cell));
    amx->dbgcode=DBG_SYMBOL;
    if (debug) {
      amx->frm=frm;     /* debugger needs this to relocate the symbols */
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_symbol_nodebug:
    GETPARAM(offs);
    cip=(cell *)((u8 *)cip + (s32)offs);
    NEXT(cip);
  op_srange:
    GETPARAM(amx->dbgaddr);     /* dimension level */
    GETPARAM(amx->dbgparam);    /* length */
    amx->dbgcode=DBG_SRANGE;
    if (debug) {
      amx->frm=frm;     /* debugger needs this to relocate the symbols */
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_srange_nodebug:
    cip+=2;
    NEXT(cip);
  op_symtag:
    GETPARAM(amx->dbgparam);    /* tag id */
    amx->dbgcode=DBG_SYMTAG;
    if (debug) {
      amx->frm=frm;     /* debugger needs this to relocate the symbols */
      amx->debug(amx);
    } /* if */
    NEXT(cip);
  op_symtag_nodebug:
    cip+=1;
    NEXT(cip);
  op_jump_pri:
    cip=(cell *)(code+(s32)pri);
    NEXT(cip);
  op_switch: {
    cell *cptr;
    cptr=(cell *)CELLPTR(*cip) + 1;      /* +1, to skip the "casetbl" opcode */
    cip=(cell *)CELLPTR(*(cptr+1));      /* preset to "none-matched" case */
    num=(s32)*cptr;             /* number of records in the case table */
    for (cptr+=2; num>0 && *cptr!=pri; num--,cptr+=2)
      /* nothing */;
    if (num>0)
      cip=(cell *)CELLPTR(*(cptr+1));    /* case found */
    NEXT(cip);
    }
  op_casetbl:
    NEXT(cip);
  op_swap_pri:
    offs=*(cell *)(data+(s32)stk);
    *(cell *)(data+(s32)stk)=pri;
    pri=offs;
    NEXT(cip);
  op_swap_alt:
    offs=*(cell *)(data+(s32)stk);
    *(cell *)(data+(s32)stk)=alt;
    alt=offs;
    NEXT(cip);
  op_pushaddr:
    GETPARAM(offs);
    PUSH(frm+offs);
    NEXT(cip);
  op_nop:
    NEXT(cip);
}
